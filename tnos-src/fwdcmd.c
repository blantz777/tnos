#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#ifdef UNIX
#include <errno.h>
#endif
#include "global.h"
#include "config.h"
#include "bm.h"
#include "mailbox.h"
#include "smtp.h"
#include "cmdparse.h"
#include "proc.h"
#include "socket.h"
#include "timer.h"
#include "usock.h"
#include "netuser.h"
#include "ax25.h"
#include "netrom.h"
#include "nr4.h"
#include "files.h"
#include "mailfor.h"
#include "hardware.h"

#ifdef MBFWD
#define NOSUBCHANNEL (NUMMBX + 10)
extern unsigned subchannels[NUMMBX];
extern int subchannelusage[NUMMBX];
extern const char DFAR *continents[];
#define numcontinents 19

int MbBID = 0;
int MbMID = 1;
char *BIDsuffix;
int UtcOffset = 0;
int MbRSTYLE = 0;
char *Mbqth = NULLCHAR;
char *Mbzip = NULLCHAR;
char *Mbfwdinfo = NULLCHAR;
char *Mbhaddress = NULLCHAR;
int Mtrace = 0;
int Mbsmtptoo = 0;
char *mbxRCall;
int FWDlzw = 1;
int FWDctlz = 0;
int Mfbb = 0;
char FWDCall[AXALEN];
int FWDmode = 1, FWDpersonal = 1, FWDbulletins = 1, FWDreverse = 1, FWDinreverse = 1;


extern int dostr __ARGS((int argc,char *argv[],const char *label, char **str));
extern int forwardreset __ARGS((int argc,char *argv[],void *p));
extern void forwardingSummary __ARGS((void));
extern char *mbxtime __ARGS((char *line));
extern void fwdproc __ARGS((int, void *, void *));

static int dombbid __ARGS((int argc,char *argv[],void *p));
static int dobidsuffix __ARGS((int argc,char *argv[],void *p));
static int dombutc __ARGS((int argc,char *argv[],void *p));
static int dombmid __ARGS((int argc,char *argv[],void *p));
static int dombrsample __ARGS((int argc,char *argv[],void *p));
static int dombrstyle __ARGS((int argc,char *argv[],void *p));
static int dombqth __ARGS((int argc,char *argv[],void *p));
static int dombzipcode __ARGS((int argc,char *argv[],void *p));
static int dombfwdinfo __ARGS((int argc,char *argv[],void *p));
static int dombhaddress __ARGS((int argc,char *argv[],void *p));
static int dombtrace __ARGS((int argc,char *argv[],void *p));
static int dombsubchannel __ARGS((int argc,char *argv[],void *p));
static int dombsmtptoo __ARGS((int argc,char *argv[],void *p));
static int dombrcall __ARGS((int argc,char *argv[],void *p));
#ifdef LZW
static int dolzw __ARGS((int argc,char *argv[],void *p));
#endif
static int domycall __ARGS((int argc,char *argv[],void *p));
static int domode __ARGS((int argc,char *argv[],void *p));
static int dopersonal __ARGS((int argc,char *argv[],void *p));
static int dobulletins __ARGS((int argc,char *argv[],void *p));
static int doreverse __ARGS((int argc,char *argv[],void *p));
static int doinreverse __ARGS((int argc,char *argv[],void *p));
static int dosummary __ARGS((int argc,char *argv[],void *p));
static int dostatus __ARGS((int argc,char *argv[],void *p));
static int doctlz __ARGS((int argc,char *argv[],void *p));
static int dombkickone __ARGS((int argc,char *argv[],void *p));
int doforward __ARGS((int argc,char *argv[],void *p));
#ifdef FBBFWD
static int dofbbstyle __ARGS((int argc,char *argv[],void *p));
#endif


static struct cmds DFAR FWDcmds[] = {
	{ "bid",	dombbid,	0, 	0,	NULLCHAR },
	{ "bidsuffix",	dobidsuffix,	0, 	0,	NULLCHAR },
	{ "bulletins",	dobulletins,	0,	0,	NULLCHAR },
	{ "ctlz",	doctlz,		0,	0,	NULLCHAR },
#ifdef FBBFWD
	{ "fbb-style",	dofbbstyle,	0,	0,	NULLCHAR },
#endif
	{ "fwdinfo", 	dombfwdinfo,	0,	0,	NULLCHAR },
	{ "haddress",	dombhaddress,	0,	0,	NULLCHAR },
	{ "inreverse",	doinreverse,	0,	0,	NULLCHAR },
	{ "kick",	dombkick,	0, 	0,	NULLCHAR },
	{ "kickone",	dombkickone,	2048, 	2,	"forward kickone <bbs> [poll]" },
#ifdef	LZW
	{ "lzw",	dolzw,		0,	0,	NULLCHAR },
#endif
	{ "mid",	dombmid,	0,	0,	NULLCHAR },
	{ "mode",	domode,		0,	0,	NULLCHAR },
	{ "mycall",	domycall,	0,	0,	NULLCHAR },
	{ "personal",	dopersonal,	0,	0,	NULLCHAR },
	{ "qth",	dombqth,	0,	0,	NULLCHAR },
	{ "rcall",	dombrcall,	0,	0,	NULLCHAR },
	{ "reset",	forwardreset,	0,	0,	NULLCHAR },
	{ "reverse",	doreverse,	0,	0,	NULLCHAR },
	{ "rsample",	dombrsample,	0,	0,	NULLCHAR },
	{ "rstyle",	dombrstyle,	0,	0,	NULLCHAR },
	{ "smtptoo",	dombsmtptoo,	0,	0,	NULLCHAR },
	{ "status",	dostatus,	0,	0,	NULLCHAR },
	{ "subchannel",	dombsubchannel,	0,	0,	NULLCHAR },
	{ "summary",	dosummary,	0,	0,	NULLCHAR },
	{ "timer",	dombtimer,	0,	0,	NULLCHAR },
	{ "trace",	dombtrace,	0,	0,	NULLCHAR },
	{ "utc",	dombutc,	0,	0,	NULLCHAR },
	{ "zipcode",	dombzipcode,	0,	0,	NULLCHAR },
	{ NULLCHAR,	NULL,		0,	0,	NULLCHAR }
};




int
doforward(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return subcmd(FWDcmds,argc,argv,p);
}


static int
dombkickone(argc,argv,p)
int argc;
char *argv[];
void *p;
{
int poll = 0;

	if (argc > 2 && tolower(argv[2][0]) == 'p')
		poll = 1;
	forwardreset(0, NULLCHARP, 0);
	fwdproc (poll, argv[1], (void *)0);
	return 0;
}


#ifdef LZW
static int
dolzw(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return setbool(&FWDlzw,"Forward using lzw",argc,argv);
}
#endif


static int
domode(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return setbool(&FWDmode,"Forwarding enabled",argc,argv);
}


static int
dopersonal(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return setbool(&FWDpersonal,"Forwarding Personal Messages",argc,argv);
}


static int
dobulletins(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return setbool(&FWDbulletins,"Forwarding Bulletins",argc,argv);
}


#ifdef FBBFWD
static int
dofbbstyle(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return setbool(&Mfbb,"FBB-style forwarding",argc,argv);
}
#endif


static int
doctlz(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return setbool(&FWDctlz,"Use ^Z intead of /EX to end messages when forwarding",argc,argv);
}

static int
doreverse(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return setbool(&FWDreverse,"Outgoing Reverse Forwarding Enabled",argc,argv);
}

static int
doinreverse(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return setbool(&FWDinreverse,"Incoming Reverse Forwarding Enabled",argc,argv);
}

/* Display or change our AX.25 address for forwarding */
static int
domycall(argc,argv,p)
int argc;
char *argv[];
void *p;
{
char tmp[AXBUF];

	if(argc < 2){
		tprintf("%s\n",pax25(tmp,FWDCall));
		return 0;
	}
	if(setcall(FWDCall,argv[1]) == -1)	{
		if (!*argv[1])
			*FWDCall = 0;
		return -1;
	}
	return 0;
}

static int
dosummary(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	forwardingSummary();
	return 0;
}

static int
dostatus(argc,argv,p)
int argc;
char *argv[];
void *p;
{
int i, first = 0;

	dobulletins (0, 0, 0);
#ifdef LZW
	dolzw (0, 0, 0);
#endif
	domode (0, 0, 0);
	dopersonal (0, 0, 0);
	doreverse (0, 0, 0);
	doinreverse (0, 0, 0);
#ifdef FBBFWD
	dofbbstyle(0, 0, 0);
#endif

	/* also give forwarding in progress report */
	for(i = 0; i < NUMMBX; ++i)	{
		if(Mbox[i] == NULLMBX)
			continue;
		if ((Mbox[i]->state == MBX_FORWARD) || (Mbox[i]->state == MBX_REVFWD))	{
			if (!first)	{
				tputs ("\nActive Forwarding Sessions:\n");
				first = 1;
			}
			tprintf ("     %-9s - %sForwarding\n", Mbox[i]->name, (Mbox[i]->state == MBX_REVFWD) ? "Reverse " : "");
		}
	}
	return (0);
}


static int
dombbid(argc,argv,p)
int argc;
char *argv[];
void *p;
{
    return setbool(&MbBID,"Original BID in R: lines",argc,argv);
}


static int
dobidsuffix(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	dostr (argc,argv,"bidsuffix",&BIDsuffix);
	if (BIDsuffix)	{
		rip(BIDsuffix);
		strupr(BIDsuffix);
	}
	return 0;
}


/*Set the difference between Local time, and UTC !*/
static int
dombutc(argc,argv,p)
int argc;
char *argv[];
void *p;
{
    if(argc < 2) {
        tputs("Local Time is UTC");
        if(UtcOffset == 0)
            tputc('\n');
        else {
            if(UtcOffset > 0)
                tputc('+');
            tprintf("%d\n",UtcOffset);
        }
        return 0;
    }
    UtcOffset = atoi(argv[1]);
    return 0;
}


static int
dombmid(argc,argv,p)
int argc;
char *argv[];
void *p;
{
    return setbool(&MbMID,"Local MID in R: lines",argc,argv);
}



int
dombrsample(argc,argv,p)
int argc;
char *argv[];
void *p;
{
time_t t;
char *cp, buf[40], thetime[100];

	time(&t);
	if (mbxRCall)
		strcpy (buf, mbxRCall);
	else
		pax25(buf,Mycall);
	if((cp = strchr(buf,'-')) != NULLCHAR)
		*cp = '\0'; /* remove SSID */
	strcpy(thetime, ptime(&t));
	if (!MbRSTYLE)	{
		tprintf("R:%s @:%s%s%s ", mbxtime(thetime), buf, (Mbhaddress) ? "." : "",
			(Mbhaddress) ? Mbhaddress : "");
		if (Mbfwdinfo)
			tprintf("[%s] ", Mbfwdinfo);
		if (Mbqth)
			tprintf("%s ", Mbqth);
		if (MbMID)
			tputs("#:7388 ");
		if (Mbzip)
			tprintf("Z:%s ", Mbzip);
		if (MbBID)	{
			strncpy (buf, (BIDsuffix) ? BIDsuffix : Hostname, 40);
			strupr (buf);
			if((cp = strchr(buf,'.')) != NULLCHAR)
				*cp = '\0';
			tprintf("$:7388_%s", buf);
		}
	} else
		tprintf("R:%s 7388@%s%s%s", mbxtime(thetime), buf, (Mbhaddress) ? "." : "",
			(Mbhaddress) ? Mbhaddress : "");
	tputc('\n');
	return 0;
}


int
dombrstyle(argc,argv,p)
int argc;
char *argv[];
void *p;
{
    return setbool(&MbRSTYLE,"W0RLI style R: lines",argc,argv);
}


/* Set the QTH to be used in R: line when forwarding*/
static int
dombqth(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	if(argc > 2) {
        tputs("Usage: mbox qth <your qth> || \"<your qth, state>\"\n");
		return 0;
	}

	if(argc < 2) {
        if(Mbqth != NULLCHAR)
            tprintf("%s\n",Mbqth);
	}
	else {
        if(Mbqth != NULLCHAR){
            free(Mbqth);
            Mbqth = NULLCHAR;   /* reset the pointer */
		}
		if(!strlen(argv[1]))
			return 0;		/* clearing the buffer */
        Mbqth = mallocw(strlen(argv[1]) + 1);
        strcpy(Mbqth, argv[1]);
	}
	return 0;
}


/*Set the ZIP to be used in the R: line when forwarding */
static int
dombzipcode(argc,argv,p)
int argc;
char *argv[];
void *p;
{
    int len;

	if(argc > 2) {
        tputs("Usage: mbox zipcode <your zip>\n");
		return 0;
	}

	if(argc < 2) {
        if(Mbzip != NULLCHAR)
            tprintf("%s\n",Mbzip);
	}
	else {
        len = strlen(argv[1]);
#ifdef notdef
        /*check for a valid zip - this is for USA only!!! - WG7J*/
        if( (len != 5) || !(atol(argv[1])) ){
            tprintf("%s: Invalid, should be 5 digits!\n",argv[1]);
            return 0;
        }
#endif
        if(Mbzip != NULLCHAR){
            free(Mbzip);
            Mbzip = NULLCHAR;   /* reset the pointer */
		}
        if(len == 0)
			return 0;		/* clearing the buffer */
        Mbzip = mallocw((unsigned)(len+1)); /* room for \0 */
        strcpy(Mbzip, argv[1]);
	}
	return 0;
}

/*Set the R: line [info] to be used when forwarding*/
static int
dombfwdinfo(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	if(argc > 2) {
        tputs("Usage: mbox fwdinfo \"<your R:-line [info]>\"\n");
		return 0;
	}

	if(argc < 2) {
        if(Mbfwdinfo != NULLCHAR)
            tprintf("%s\n",Mbfwdinfo);
	}
	else {
        if(Mbfwdinfo != NULLCHAR){
            free(Mbfwdinfo);
            Mbfwdinfo = NULLCHAR;   /* reset the pointer */
		}
		if(!strlen(argv[1]))
			return 0;		/* clearing the buffer */
        Mbfwdinfo = mallocw(strlen(argv[1]) + 1);
        strcpy(Mbfwdinfo, argv[1]);
	}
	return 0;
}


/*Set the hierachical address to be used in R: line when forwarding*/
static int
dombhaddress(argc,argv,p)
int argc;
char *argv[];
void *p;
{
int k;
char *cp;

	if(argc > 2) {
		tputs("Usage: mbox haddress <your H-address (without call)>\n");
		return 0;
	}

	if(argc < 2) {
		if(Mbhaddress != NULLCHAR)
			tprintf("%s\n",Mbhaddress);
	} else {
		/*make sure they're lower case*/
		strlwr(argv[1]);
		/* check for a proper, 4 character continent */
		for (k = 0; k < numcontinents; k++)	{
			if (((cp = strstr(argv[1], continents[k])) != NULLCHAR) && (*(cp-1) == '.') && (*(cp-5) == '.') && !cp[4])
				break;
		}
		if (k == numcontinents)	{
			tputs("Sorry, but that is not a proper haddress. The continent must be 4-characters.\n");
			return 0;
		}

		if(Mbhaddress != NULLCHAR)	{
			free(Mbhaddress);
			Mbhaddress = NULLCHAR;   /* reset the pointer */
		}
		if(!strlen(argv[1]))
			return 0;		/* clearing the buffer */
		Mbhaddress = mallocw(strlen(argv[1]) + 1);
		strcpy(Mbhaddress, argv[1]);
		/*make sure they're upper case*/
		strupr(Mbhaddress);
	}
	return 0;
}


static int
dombtrace(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return setbool(&Mtrace,"Mailbox trace flag",argc,argv);
}


static int
dombsubchannel(argc,argv,p)
int argc;
char *argv[];
void *p;
{
int netnum;
char buf[60], *cp;

	if (argc == 1)	{
		for (netnum = 0; netnum < NUMMBX; netnum++)
			tprintf ("Subchannel %2d: Maximum Fwds - %2d, Currently - %2d\n", netnum, (int) subchannels[netnum], (int) subchannelusage[netnum]);
		return 0;
	}
	if (argv[1][0] == '?')	{
		tputs ("Usage: mbox subchannel channel# [maxfwds]\n");
		return 0;
	}
	netnum = atoi (argv[1]);
	if (netnum > NUMMBX)	{
		tprintf ("Valid subchannel numbers are 0 through %d\n", NUMMBX);
		return 0;
	}
	sprintf (buf, "Maximum Forwarding Sessions on Subchannel %d", netnum);
	cp = argv[1];
	argv[1] = argv[2];
	argv[2] = cp;
	return setuns(&subchannels[netnum],buf,argc - 1,argv);
}


static int
dombsmtptoo(argc,argv,p)
int argc;
char *argv[];
void *p;
{
    return setbool(&Mbsmtptoo,"Bbs forwards SMTP headers",argc,argv);
}


static int
dombrcall(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	dostr (argc,argv,"rcall",&mbxRCall);
	if (mbxRCall)	{
		rip(mbxRCall);
		strupr(mbxRCall);
	}
	return 0;
}


#endif /* MBFWD */
