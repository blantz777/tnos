/* The following code will broadcast 'Mail for:' beacons
 * for private users with unread mail on a regular interval
 *
 * Also contains the commands to set the R: header read options
 * with the 'bulletin' command.
 *
 * original: 920306
 * rewritten: 920326
 * Copyright 1992, Johan. K. Reinalda, WG7J/PA3DIS
 * Permission granted for non-commercial use only!
 */
#ifdef MSDOS
#include <dir.h>
#include <dos.h>
#endif
#ifdef UNIX
#include <ctype.h>
#endif
#include "global.h"
#include "files.h"
#include "dirutil.h"
#include "bm.h"
#include "cmdparse.h"
#include "timer.h"
#include "pktdrvr.h"
#include "ax25.h"
#include "mailfor.h"
#include "socket.h"
#include "commands.h"
#include "x.h"


#ifdef MAILFOR
#ifdef AX25

#define MAXMFLEN 256
static struct timer Mftimer;
static char ax_mftext[MAXMFLEN+1] = "Mail for:";
#define DEFMFLEN 9
int mflen = DEFMFLEN; /*Initial lenght of mail-for string*/

#ifdef HOLDMONITOR
char *HOLDsound;
int HOLDmode, HOLDindicator;
#endif

#ifdef ALERTMONITOR
char *ALERTsound;
int ALERTmode, ALERTindicator;
#endif

extern int CountConfUsers __ARGS((void));
extern unsigned long filelength __ARGS((int));
extern int issysarea __ARGS((const char *name));
int checknewmail __ARGS((char *area));
int mf_exclude __ARGS((char *name));
void countMessages __ARGS((void));
int setmailfor __ARGS((void));
void ax_mf __ARGS((struct iface *ifp));
void Mftick __ARGS((void *v));
int dombmailfor __ARGS((int argc,char **argv,void *p));


struct no_mf *No_mf = NULLMF;

#ifdef ALERTMONITOR
struct mfalert *mf_alerts = NULLMFA;
#endif

/*Read a private message area's control file, searching for unread mail
 *this is indicated by the status int
 */

int
#ifdef PROTOTYPES
checknewmail(char *area)
#else
checknewmail(area)
char *area;
#endif
{
FILE *fp;
char mailbox[100];
long size;
int i, nmsgs;
struct	let *cmsg;
struct let *new;
int ret = 0;

	sprintf(mailbox,"%s/control/%s.ctl",Mailspool,area);
	if((fp = fopen(mailbox,READ_BINARY)) != NULLFILE)	{
		size = filelength (fileno(fp));
		new = (struct let *) malloc ((unsigned int)size);
		pwait (NULL);
		fread (new, (unsigned int)size, 1, fp);
		fclose(fp);
		pwait (NULL);
		nmsgs = (int) (size / (long) sizeof(struct let));
		for (cmsg = new,i = 0; i < nmsgs; i++, cmsg++)	{
			if (!(cmsg->status & BM_READ))	{
				ret = 1;
				break;
				}
			}
		free (new);
		}
	return ret;
}


/* Check name with exclude list;
 * returns 1 if found, 0 if not
 */
int
#ifdef PROTOTYPES
mf_exclude(char *name)
#else
mf_exclude(name)
char *name;
#endif
{
struct no_mf *nm;

    /*Now check the 'exclude' list*/
    for(nm=No_mf;nm!=NULLMF;nm=nm->next) {
        if(!stricmp(nm->area,name))
            return 1;
    }
    return 0;
}


#ifdef CONVERS
static char ActiveMessages[] = "Active Messages: %ld  (%s in conference sessions)";
#else
static char ActiveMessages[] = "Active Messages: %ld";
#endif
long ACTIVEMessages;

void
countMessages()
{
char buf[128];
struct ffblk ff;
long size;

	ACTIVEMessages = 0;
	sprintf(buf,"%s/control/*.ctl",Mailspool);
	if (findfirst(buf, &ff, 0) == 0) {
		do {
			pwait(NULL);    /* Let others run */
			sprintf (buf, "%s/control/%s", Mailspool, ff.ff_name);
			size = fsize (buf);
			ACTIVEMessages += (size / 14L);
		} while (findnext(&ff) == 0);
	}
}


int
#ifdef PROTOTYPES
setmailfor(void)
#else
setmailfor()
#endif
{
char buf[80];
struct ffblk ff;

    sprintf(buf,"%s/*.txt",Mailspool);
    if (findfirst(buf, &ff, 0) == 0) {
        do {
            pwait(NULL);    /* Let others run */
            *(strchr(ff.ff_name,'.')) = '\0';
            /*must be private mail area, and not on exclude list !*/
            if(!issysarea(ff.ff_name) && !mf_exclude(ff.ff_name)) {
                if((strlen(ax_mftext) + strlen(ff.ff_name)) > MAXMFLEN - 1)
                    break; /* That's all folks */
                if(checknewmail(ff.ff_name)) {
                    strcat(ax_mftext," ");
                    strcat(ax_mftext,ff.ff_name);
                }
            }
           } while (findnext(&ff) == 0);
    }

    countMessages();

    return strlen(ax_mftext);
}


/*This is the low-level broadcast function.*/
void
#ifdef PROTOTYPES
ax_mf(struct iface *ifp)
#else
ax_mf(ifp)
struct iface *ifp;
#endif
{
struct mbuf *bp;
int inconference = 0;
char fakestr[8];

	/* prepare the header */
    if((bp = alloc_mbuf(mflen)) == NULLBUF)
		return;

    /*copy the data into the packet*/
    bp->cnt = mflen;
    memcpy(bp->data,ax_mftext,(unsigned int)mflen);

    /* send it */
    (*ifp->output)(ifp, Ax25multi[MAILCALL], ifp->hwaddr,
        PID_NO_L3, bp);


	/* prepare the header */
    if((bp = alloc_mbuf((int)(strlen(ActiveMessages)+16))) == NULLBUF)
		return;

    /*copy the data into the packet*/
#ifdef CONVERS
    inconference = CountConfUsers();
    sprintf(bp->data,ActiveMessages, ACTIVEMessages, (inconference) ? itoa(inconference, fakestr, 10) : "NONE");
#else
    sprintf(bp->data,ActiveMessages, ACTIVEMessages);
#endif
    bp->cnt = strlen (bp->data);

    /* send it */
    (*ifp->output)(ifp, Ax25multi[MAILCALL], ifp->hwaddr,
        PID_NO_L3, bp);
}


void
#ifdef PROTOTYPES
Mftick(void *v OPTIONAL)
#else
Mftick(v)
void *v;
#endif
{
struct iface *ifp = Ifaces;

    stop_timer(&Mftimer); /* in case this was 'kicked' with a 'mailfor now'*/

    /*Now find private mail areas with unread mail.
     *add these to the info-line
     */
    ax_mftext[DEFMFLEN] = '\0'; /* Back to only 'Mail for:' again*/
    if((mflen=setmailfor()) < DEFMFLEN+1) {
        start_timer(&Mftimer);
        return; /* No unread mail */
    }

    /*broadcast it on all configured interfaces*/
    for(ifp=Ifaces;ifp != NULL;ifp=ifp->next)
        if(ifp->flags & MAIL_BEACON)
            ax_mf(ifp);
	/* Restart timer */
    start_timer(&Mftimer) ;
}


#ifdef ALERTMONITOR
static int domfalert __ARGS((int argc,char *argv[],void *p));
#endif
static int domfexclude __ARGS((int argc,char *argv[],void *p));
#ifdef HOLDMONITOR
static int domfhold __ARGS((int argc,char *argv[],void *p));
#endif
static int domfnow __ARGS((int argc,char *argv[],void *p));
int domftimer __ARGS((int argc,char *argv[],void *p));


static struct cmds DFAR MFORtab[] = {
#ifdef ALERTMONITOR
	{ "alert",	domfalert,	0, 0, NULLCHAR },
#endif
	{ "exclude",	domfexclude,	0, 0, NULLCHAR },
#ifdef HOLDMONITOR
	{ "hold",	domfhold,	0, 0, NULLCHAR },
#endif
	{ "now",	domfnow,	0, 0, NULLCHAR },
	{ "timer",	domftimer,	0, 0, NULLCHAR },
	{ NULLCHAR,	NULL,		0, 0, NULLCHAR }
};


int
dombmailfor(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return subcmd(MFORtab,argc,argv,p);
}


int
domftimer(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
int inconference = 0;
char fakestr[8];

	if(argc < 2)	{    /* set the timer */
		tprintf ("Mail-for timer: %lu/%lu\n",
			read_timer (&Mftimer)/1000L,
			dur_timer (&Mftimer)/1000L);
		if (ACTIVEMessages)	{
#ifdef CONVERS
			inconference = CountConfUsers();
			tprintf (ActiveMessages, ACTIVEMessages, (inconference) ? itoa(inconference, fakestr, 10) : "NONE");
#else
			tprintf (ActiveMessages, ACTIVEMessages);
#endif
			tputs ("\n");
		}
		if(mflen > DEFMFLEN)
			tprintf ("%s\n", ax_mftext);
		tputs ("\n");
	        return 0;
	}
	Mftimer.func = (void (*)__ARGS((void *)))Mftick;/* what to call on timeout */
	Mftimer.arg = NULL;        /* dummy value */
	set_timer (&Mftimer, atol (argv[1]) * 1000L); /* set timer duration */
	Mftick (NULL); /* Do one now and start it all!*/
	return 0;
}


int
domfnow(argc,argv,p)
int argc OPTIONAL;
char *argv[] OPTIONAL;
void *p OPTIONAL;
{
       	Mftick(NULL);
        return 0;
}


int
domfexclude(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL; 
{
struct no_mf *nm;
int i;

       	if (argc == 1) { /*just list them*/
		for (nm = No_mf; nm != NULLMF; nm = nm->next)
	                tprintf ("%s ", nm->area);
		tputc ('\n');
	} else { 	/*add some call(s)*/
		for (i = 1; i < argc; i++) {
	                if (strlen (argv[i]) > 8) {
               			tprintf ("Invalid: %s\n", argv[i]);
				continue;
               		}
			nm = callocw (1, sizeof (struct no_mf));
	                strcpy (nm->area, argv[i]);
               		/* add to list */
	                nm->next = No_mf;
               		No_mf = nm;
           	}
       	}
       	return 0;
}


#ifdef HOLDMONITOR
static int domfhmode __ARGS((int argc,char *argv[],void *p));
static int domfhclear __ARGS((int argc,char *argv[],void *p));
static int domfhstatus __ARGS((int argc,char *argv[],void *p));
#ifdef SOUNDS
static int domfhsound __ARGS((int argc,char *argv[],void *p));
#endif

static struct cmds DFAR MFHOLDtab[] = {
	{ "clear",	domfhclear,	0, 0, NULLCHAR },
	{ "mode",	domfhmode,	0, 0, NULLCHAR },
#ifdef SOUNDS
	{ "sound",	domfhsound,	0, 0, NULLCHAR },
#endif
	{ "status",	domfhstatus,	0, 0, NULLCHAR },
	{ NULLCHAR,	NULL,		0, 0, NULLCHAR }
};


int
domfhold(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return subcmd (MFHOLDtab, argc, argv, p);
}


int
domfhclear(argc,argv,p)
int argc OPTIONAL;
char *argv[] OPTIONAL;
void *p OPTIONAL;
{
	HOLDindicator = 0;
#ifdef XSERVER
	xnotify (X_HOLD);
#endif
	return 0;
}


int
domfhmode(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	return setbool (&HOLDmode,"Monitoring for HELD messages", argc, argv);
}


int
domfhstatus(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	return setbool (&HOLDindicator,"HELD messages status", argc, argv);
}


#ifdef SOUNDS
int
domfhsound(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	return (setsoundstr (argc, argv, &HOLDsound));
}
#endif /* SOUNDS */

#endif /* HOLDMONITOR */

#ifdef ALERTMONITOR
static int domfaclear __ARGS((int argc,char *argv[],void *p));
static int domfambox __ARGS((int argc,char *argv[],void *p));
static int domfamode __ARGS((int argc,char *argv[],void *p));
static int domfastatus __ARGS((int argc,char *argv[],void *p));
#ifdef SOUNDS
static int domfasound __ARGS((int argc,char *argv[],void *p));
#endif

static struct cmds DFAR MFALERTtab[] = {
	{ "clear",	domfaclear,	0, 0, NULLCHAR },
	{ "mbox",	domfambox,	0, 0, NULLCHAR },
	{ "mode",	domfamode,	0, 0, NULLCHAR },
#ifdef SOUNDS
	{ "sound",	domfasound,	0, 0, NULLCHAR },
#endif
	{ "status",	domfastatus,	0, 0, NULLCHAR },
	{ NULLCHAR,	NULL,		0, 0, NULLCHAR }
};


int
domfalert(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return subcmd (MFALERTtab, argc, argv, p);
}


int
domfaclear(argc,argv,p)
int argc OPTIONAL;
char *argv[] OPTIONAL;
void *p OPTIONAL;
{
	ALERTindicator = 0;
#ifdef XSERVER
	xnotify (X_ALERT);
#endif
	return 0;
}


int
domfamode(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	return setbool (&ALERTmode, "Alerting of incoming messages to defined areas", argc, argv);
}


int
domfastatus(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	return setbool (&ALERTindicator, "Incoming message alert", argc, argv);
}


int
domfambox(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
struct mfalert *mf;
int i;

       	if (argc == 1) { /*just list them*/
		for (mf = mf_alerts; mf != NULLMFA; mf = mf->next)
	                tprintf ("%s ", mf->area);
		tputc ('\n');
	} else { 	/*add some area(s)*/
		for (i = 1; i < argc; i++) {
	                if (strlen (argv[i]) > 8) {
               			tprintf ("Invalid: %s\n", argv[i]);
				continue;
               		}
			mf = callocw (1, sizeof (struct mfalert));
	                strcpy (mf->area, argv[i]);
               		/* add to list */
	                mf->next = mf_alerts;
               		mf_alerts = mf;
           	}
       	}
       	return 0;
}


#ifdef SOUNDS
int
domfasound(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	return (setsoundstr (argc, argv, &ALERTsound));
}
#endif /* SOUNDS */


void
alertarea (area)
char *area;
{
struct mfalert *mf;

	if (!ALERTmode)
		return;
	for (mf = mf_alerts; mf != NULLMFA; mf = mf->next)	{
		if (!stricmp (area, mf->area))	{
			ALERTindicator = 1;
#ifdef XSERVER
			xnotify (X_ALERT);
#endif
#ifdef SOUNDS
			playsound (ALERTsound);
#endif
		}
	}

}

#endif /* ALERTMONITOR */

#endif /* AX25 */
#endif /* MAILFOR */

/*************************************************************************/

int BBSlookup __ARGS((char *bbs));

struct bbs MyFwds[NUMFWDBBS];
int Numfwds = 0;

#ifdef RLINE

/* Depending on the flag set, the mailbox will
 * read the message's original date,
 * the correct 'from' address (instead of the user%forwardbbs@myhost),
 * and for buls set the X-Forwarded options to prevent
 * unneccesary forward attempts
 * all from the R: lines supplied by the bbs system
 * 920311 - WG7J
 */
static int dobulrdate __ARGS((int argc,char *argv[],void *p));
static int dorreturn __ARGS((int argc,char *argv[],void *p));
static int dombloophold __ARGS((int argc,char *argv[],void *p));
static int dofwdcheck __ARGS((int argc,char *argv[],void *p));
static int dombhold __ARGS((int argc,char *argv[],void *p));
int dombrline __ARGS((int argc,char *argv[],void *p));

int Rdate = 0;
int Rreturn = 0;
int Rfwdcheck = 0;

static struct cmds DFAR Rlinetab[] = {
    { "check",    dofwdcheck,	0, 0, NULLCHAR },
    { "date",     dobulrdate,	0, 0, NULLCHAR },
    { "hold",     dombhold,	0, 0, NULLCHAR },
    { "loophold", dombloophold,	0, 0, NULLCHAR },
    { "return",   dorreturn,	0, 0, NULLCHAR },
    { NULLCHAR,	  NULL,		0, 0, NULLCHAR }
};

void ReadFwdBbs(void);

static int
dobulrdate(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
    return setbool(&Rdate,"Use R: for orig. date",argc,argv);
}

int Mbloophold = 2;

/* set loop detection threshold - WG7J */
static int
dombloophold(argc, argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
    return setint(&Mbloophold,"Loop hold after",argc,argv);
}

static int
dorreturn(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
    return setbool(&Rreturn,"Use R: for ret. addr.",argc,argv);
}


static int
dofwdcheck(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
    register int i;

    setbool(&Rfwdcheck,"Use R: to check buls",argc,argv);
    if((argc == 1) && Rfwdcheck && Numfwds) { /*list the bbses we check*/
        tputs("Checking for:");
        for(i=0;i<Numfwds;i++)
            tprintf(" %s",MyFwds[i].name);
        tputc('\n');
    } else {
        if(Rfwdcheck)
            ReadFwdBbs();
    }
    return 0;
}




static int
dombhold(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	return setbool(&MbHolding,"Hold local bulletins for review",argc,argv);
}

int
#ifdef PROTOTYPES
dombrline(int argc,char **argv,void *p)
#else
dombrline(argc,argv,p)
int argc;
char *argv[];
void *p;
#endif
{
    return subcmd(Rlinetab,argc,argv,p);
}


void
ReadFwdBbs() {
struct fwdbbs *f;

	Numfwds = 0;    /* reset */
	while (Numfwds < NUMFWDBBS)	{
		f = fwdread (NULLCHAR, Numfwds);	/* get first BBS entry */
		if (f == NULLFWDBBS)
			break;
		strcpy(MyFwds[Numfwds++].name,strupr(f->name));
		fwdfree (f);
	}
	
    return;
}

#endif /* RLINE */


int
BBSlookup (bbs)
char *bbs;
{
int retval;

    for (retval = 0; retval < Numfwds; retval++)
    	if (!stricmp (MyFwds[retval].name, bbs))
    		break;
    if (retval == Numfwds)
    	return -1;
    else
    	return retval;
}


