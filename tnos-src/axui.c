#include <ctype.h>
#include "global.h"
#ifdef AXUI
#include "session.h"
#include "smtp.h"
#include "usock.h"
#include "socket.h"
#include "mailbox.h"
#include "commands.h"
#include "ax25.h"
#include "pktdrvr.h"
#include "iface.h"
  
extern char *skipnonwhite __ARGS((char *ptr));
extern char *skipwhite __ARGS((char *ptr));
int doaxui __ARGS((int argc, char *argv[],void *p));
void axui_input __ARGS((struct iface *iface,struct ax25_cb *axp,char *src,char *dest,struct mbuf *bp,int mcast));
int Axui_sock = -1;  /* Socket number listening for AX25 UI frames */
static struct iface *axif;

  
int doaxui(int argc, char *argv[],void *p) {
char *cp;
char name[AXBUF];
char buf[MBXLINE];
int i;
char tmpcall[AXALEN];
char tmpcall2[AXALEN];
struct session *sp;
struct mbuf *bp;
struct iface *ifc;
int first = 1;
  
	/* Check if this comes from console */
	if(Curproc->input != Command->input)
		return 0;

	/* Check to see if AXUI is already running. Only one copy at a time */
	if (Axui_sock != -1)	{
		tprintf("%s already running\n", Sestypes[AXUITNC]);
		return 1;
	}

	if(((axif = if_lookup(argv[1])) != NULLIF) && (axif->type != CL_AX25)) {
		tprintf("Iface %s not an AX25 type interface\n",argv[1]);
		return 1;
	}
	if (axif == NULLIF)	{
		tprintf("Iface %s not defined\n",argv[1]);
		return 1;
	}

	if (argc < 3 || setcall (tmpcall, argv[2]) == -1)
		memcpy (tmpcall, Ax25multi[IDCALL], AXALEN);

	/* Now everything seems okay ! Get a session */
	if((sp = newsession(name,AXUITNC,1)) == NULLSESSION) {
		tputs(TooManySessions);
		return 0;
	}
  
restart:
	tprintf("%s%s session %d UI frames %s->%s on interface %s\n", 
		(first) ? "" : "\n", Sestypes[sp->type],sp->index, pax25(tmpcall2, AXuser), pax25(name,tmpcall), axif->name);
	Axui_sock = Curproc->output;
	first = 0;
  
	/* Process whatever's typed on the terminal */
	memset(buf,0,MBXLINE);   /* Clear the input buffer */
	while(recvline(Curproc->input,buf,sizeof(buf)-1) >= 0) {
		if(buf[0] == '/') {
			cp = skipnonwhite(buf);
			cp = skipwhite(cp);
			rip (cp);
			/* process commands */
			switch(tolower(buf[1])) {
				case 'h':
				case '?':	tprintf("<Cmds>: /c=call /i=iface /q-quit\n");
						goto restart;
						break;
				case 'c':	if (setcall (tmpcall2, cp) == -1)
							break;
						memcpy (tmpcall, tmpcall2, AXALEN);
						goto restart;
						break;
				case 'i':	if(((ifc = if_lookup(cp)) != NULLIF) && (ifc->type == CL_AX25)) {
							axif = ifc;
							goto restart;
						} else
							tputs ("<invalid interface>\n");
						break;
				case 'b':
				case 'e':
				case 'q':	goto done;
						break;
			}
		} else	{
			i = strlen(buf);
			if((bp = alloc_mbuf(i)) == NULLBUF)
				goto done;
			bp->cnt = i;	
			memcpy(bp->data,buf,(size_t)i);

			(*axif->output)(axif, tmpcall, AXuser, PID_NO_L3, bp);	/* send it */
		}
		usflush(Curproc->output);
		memset(buf,0,MBXLINE);   /* Clear the input buffer */
	}
done:
	Axui_sock = -1;
	tprintf("\n%s session %u closed: EOF\n", Sestypes[sp->type],sp->index);
	keywait(NULLCHAR,1);
	freesession(sp);
	return 0;
}

  

static char lastsrc[AXALEN], lastdest[AXALEN];

void
axui_input(iface,axp,src,dest,bp,mcast)
struct iface *iface;
struct ax25_cb *axp;
char *src;
char *dest;
struct mbuf *bp;
int mcast;
{
time_t timer;
char *cp;
char buf[256];
int16 n;

	if(Axui_sock != -1)	{
		time(&timer);
		cp = ctime(&timer);
		cp[24] = '\0';
		if (memcmp (lastsrc, src, AXALEN) || memcmp (lastdest, dest, AXALEN))
			usprintf (Axui_sock, "\n%s - %s recv: %s->%s:\n", cp, iface->name, pax25(lastsrc,src), pax25(lastdest, dest));
		while((n = pullup(&bp,buf,sizeof(buf))) != 0)	{
			buf[n] = 0;
			usputs (Axui_sock, buf);
		}
		if (buf[n - 1] != '\n')
			usputc (Axui_sock, '\n');
		usflush (Axui_sock);
	}
	free_p(bp);
}


#endif /* AXUI */
