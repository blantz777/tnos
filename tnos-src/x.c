#include "global.h"

#include <sys/types.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mbuf.h"
#include "netuser.h"
#include "tcp.h"
#include "usock.h"
#include "socket.h"
#include "sockaddr.h"
#include "bldsaddr.h"
#include "commands.h"
#include "domain.h"
#include "x.h"

#ifdef XSERVER

#ifdef STATS_USE
extern long MiscUsers;
#endif

#ifdef HOLDMONITOR
extern int HOLDindicator;
#endif
#ifdef ALERTMONITOR
extern int ALERTindicator;
#endif

static struct xcontrol *Xclients = NULLX;
static struct xhost *Xhosts = NULLXHOST;

extern int ScreenedCall;
extern char *ScreenedCaller;
static int Sx = -1;
static const char DFAR xlistener[] = "Xwindows listener";
static const char DFAR xserver[] = "Xwindows server";
void variable_expansion __ARGS((struct mbuf **bp));
extern int BbsUsers, FtpUsers, Tutored;
int CountConfUsers (void);
extern struct cmds DFAR Cmds[];
void netPrompt __ARGS((void));
extern char *NextCmdMsg;
extern short NextCmd;


static int xhostlookup __ARGS((char *name));
static void xserv __ARGS((int s, void *ds, void *p));
static char *xhostchk __ARGS((int s));
static int doxhosts __ARGS((int argc,char *argv[],void *p));
static int doxconnected __ARGS((int argc,char *argv[],void *p));


/* xwindows subcommand table */
static struct cmds DFAR Xtab[] = {
	{ "connected",		doxconnected,		0, 0, NULLCHAR },
	{ "hosts",		doxhosts,		0, 0, NULLCHAR },
	{ NULLCHAR,		NULL,			0, 0, NULLCHAR }
};


int
doxwindows(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return subcmd(Xtab,argc,argv,p);
}


static int
doxhosts(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
struct xhost *x;
int i;

	if(argc == 1)		{ 	/*just list them*/
		for (x = Xhosts; x != NULLXHOST; x = x->next)
	                tprintf("%s ", x->host);
		tputc('\n');
	} else { 	/* add some xhost(s) */
		for(i = 1; i < argc; i++) {
			x = callocw(1,sizeof(struct xhost));
	                x->host = strdup(argv[i]);
               		/* add to list */
	                x->next = Xhosts;
               		Xhosts = x;
        	}
       	}
       	return 0;
}



static int
doxconnected(argc,argv,p)
int argc OPTIONAL;
char *argv[] OPTIONAL;
void *p OPTIONAL;
{
struct xcontrol *x;

	for (x = Xclients; x != NULLX; x = x->next)
                tprintf("%s ", x->host);
	tputc('\n');
       	return 0;
}



int
xserver0(argc,argv,p)
int argc OPTIONAL;
char *argv[] OPTIONAL;
void *p OPTIONAL;
{
	return (deleteserver (&Sx));
}


int
xserver1(argc, argv, p)
int argc;
char *argv[];
void *p OPTIONAL;
{
int port = IPPORT_X;

	if (argc > 1)	{
		port = atoi (argv[1]);
		tprintf ("Starting Xserver on port %d\n", port);
	}
	return (installserver (argc, argv, &Sx, xlistener, port,
		xserver, xserv, 512, NULL));

}


static void
xserv(s,ds,p)
int s;
void *ds OPTIONAL;
void *p OPTIONAL;
{
struct mbuf *bp;
int datalen;
struct xcontrol x;

	sockowner(s,Curproc);	/* We own it now */
	/* Secede from the parent's sockets, and use the network socket that
	 * was passed to us for both input and output. The reference
	 * count on this socket will still be 1; this allows the domboxbye()
	 * command to work by closing that socket with a single call.
	 * If we return, the socket will be closed automatically.
	 */
	close_s(Curproc->output);
	close_s(Curproc->input);
	Curproc->output = Curproc->input = x.s = s;

	if (!(x.host = xhostchk (s)))	{
		usprintf (s,"TNOS XSession denied! No permission........\n");
		log (s, "XServer access denied!");
	} else	{
	
		log(s, "open Xserver");
#ifdef STATS_USE
		STATS_adduse (1);
		MiscUsers++;
#endif
		x.txstatusinfo = 0;
		x.next = Xclients;
		Xclients = &x;
		netPrompt();
	
		/* Process input on the connection */
		while(1)	{
			if((datalen = socklen(s,0)) > 0)	{
				if (recv_mbuf(s,&bp,0,NULLCHAR,0) == -1)
					break;
				variable_expansion (&bp);
				if (!strnicmp (bp->data, "ex", 2))
					break;
				if (!strnicmp (bp->data, "bbs", 2))	{
					tprintf (SCMD"start_bbs_session"ECMD);
					continue;
				}
				if (!strnicmp (bp->data, "txstat", 6))	{
					char *cp;
					cp = skipnonwhite (bp->data);
					cp = skipwhite (cp);
					x.txstatusinfo = atoi(cp);
					xnotify (X_ALL);
				} else
					(void)cmdparse(Cmds,bp->data, NULL);
				free_p(bp);
				netPrompt();
			} else if(datalen < 0)
				break;
			if (!datalen)
				mspause (500);
		}
#ifdef STATS_USE
		MiscUsers--;
#endif
		free (x.host);

		if (Xclients == &x)
			Xclients = x.next;
		else	{
			struct xcontrol *xp;

			for (xp = Xclients; xp != NULLX; xp = xp->next)	{
				if (xp->next == &x)	{
					xp->next = x.next;
					break;
				}
			}
		}
	}
	close_s(s);
	s = -1;
}


void
xnotify(which)
int which;
{
struct xcontrol *x;

	for (x = Xclients; x != NULLX; x = x->next)	{
		if (!x->txstatusinfo)
			continue;
		if (which & X_BBS)
			usprintf (x->s, SCMD"set STATbbs %d"ECMD, BbsUsers);
		if (which & X_CONF)
			usprintf (x->s, SCMD"set STATconf %d"ECMD, CountConfUsers());
		if (which & X_FTP)
			usprintf (x->s, SCMD"set STATftp %d"ECMD, FtpUsers);
		if (which & X_TUT)
			usprintf (x->s, SCMD"set STATtut %d"ECMD, Tutored);
		if (which & X_SCREEN)	{
			usprintf (x->s, SCMD"set STATscreencaller %s"ECMD,
				(ScreenedCaller) ? ScreenedCaller : "(none)");
			usprintf (x->s, SCMD"set STATscreen %d"ECMD, ScreenedCall);
		}
#ifdef HOLDMONITOR
		if (which & X_HOLD)
			usprintf (x->s, SCMD"set STAThold %d"ECMD, HOLDindicator);
#endif
#ifdef ALERTMONITOR
		if (which & X_ALERT)
			usprintf (x->s, SCMD"set STATalert %d"ECMD, ALERTindicator);
#endif
		if (which & X_MSG)	{
			char *cp, *cp2;
			cp = strdup ((NextCmd) ? NextCmdMsg : "");
			while ((cp2 = strpbrk (cp, "[]{}")) != NULLCHAR)
				*cp2 = ' ';
			usprintf (x->s, SCMD"set STATmsg { %s}"ECMD, cp);
			free (cp);
		}
	}
}


static char *
xhostchk (s)
int s;
{
struct sockaddr fsocket;
int i, trans;
char *retval = NULLCHAR;
char *cptr, *cptr2;

	i = SOCKSIZE;
	trans = DTranslate; /* Save IP address translation state */
	DTranslate = 0;     /* Force output to be numeric IP addr*/
	getpeername(s,(char *)&fsocket,&i);
	cptr = psocket(&fsocket);
	if ((cptr2 = strchr(cptr, ':')) != NULLCHAR)
		*cptr2 = 0;
	if (xhostlookup (cptr))
		retval = strdup (cptr);
	DTranslate = trans;             /* Restore original state */
	return retval;
}


static int
xhostlookup(name)
char *name;
{
struct xhost *x;

	for (x = Xhosts; x != NULLXHOST; x = x->next) {
		if (!stricmp (x->host, name))
			return 1;
	}
	return 0;
}


#endif /* XSERVER */
