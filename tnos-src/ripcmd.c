/* RIP-related user commands
 *   Al Broscious, N3FCT
 *   Phil Karn, KA9Q
 */
#include <stdio.h>
#include "global.h"
#include "mbuf.h"
#include "netuser.h"
#include "internet.h"
#include "cmdparse.h"
#include "timer.h"
#include "iface.h"
#include "udp.h"
#include "rip.h"
#include "commands.h"

struct cmds DFAR Ripcmds[] = {
	{ "accept",	dodroprefuse,	0,	2,
	  "rip accept <gateway> " },
	{ "add",	doripadd,	0,	3,
	  "rip add <dest> <interval> [<flags>]" },
	{ "drop",	doripdrop,	0,	2,
	  "rip drop <dest>" },
	{ "kick",	doripkick,	0,	0,	NULLCHAR },
	{ "merge",	doripmerge,	0,	0,	NULLCHAR },
	{ "refuse",	doaddrefuse,	0,	2,
	  "rip refuse <gateway>" },
	{ "request",	doripreq,	0,	2,	NULLCHAR },
	{ "status",	doripstat,	0,	0,	NULLCHAR },
	{ "trace",	doriptrace,	0,	0,	NULLCHAR },
	{ "ttl",	doripttl,	0,	0,	NULLCHAR },
	{ NULLCHAR,	NULL,		0,	0,	NULLCHAR }
};

int
dorip(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return subcmd(Ripcmds,argc,argv,p);
}

/* Add an entry to the RIP output list */
int
doripadd(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	char flags = 0;

	if(argc > 3)
		flags = atoi(argv[3]);

	return rip_add(resolve(argv[1]),atol(argv[2]),flags);
}

/* Add an entry to the RIP refuse list */
int
doaddrefuse(argc,argv,p)
int argc OPTIONAL;
char *argv[];
void *p OPTIONAL;
{
	return riprefadd(resolve(argv[1]));
}

/* Drop an entry from the RIP output list */
int
doripdrop(argc,argv,p)
int argc OPTIONAL;
char *argv[];
void *p OPTIONAL;
{
	return rip_drop(resolve(argv[1]));
}

int
doripkick(argc,argv,p)
int argc OPTIONAL;
char *argv[] OPTIONAL;
void *p OPTIONAL;
{
	register struct rip_list *rl;

	rl = (struct rip_list *)Rip_list;
	if(Rip_list != NULLRL)
		for(rl = Rip_list; rl != NULLRL; rl = rl->next)
			rip_shout(rl);
	return 0;
}

/* Drop an entry from the RIP refuse list */
int
dodroprefuse(argc,argv,p)
int argc OPTIONAL;
char *argv[];
void *p OPTIONAL;
{
	return riprefdrop(resolve(argv[1]));
}

/* Initialize the RIP listener */
int
doripinit(argc,argv,p)
int argc OPTIONAL;
char *argv[] OPTIONAL;
void *p OPTIONAL;
{
	return rip_init();
}
int
doripstop(argc,argv,p)
int argc OPTIONAL;
char *argv[] OPTIONAL;
void *p OPTIONAL;
{
	del_udp(Rip_cb);
	Rip_cb = NULLUDP;
	return 0;
}
int
doripreq(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	int16 replyport;

	if(argc > 2)
		replyport = atoi(argv[2]);
	else
		replyport = RIP_PORT;
	return ripreq(resolve(argv[1]),replyport);
}
/* Dump RIP statistics */
int
doripstat(argc,argv,p)
int argc OPTIONAL;
char *argv[] OPTIONAL;
void *p OPTIONAL;
{
	struct rip_list *rl;
	struct rip_refuse *rfl;

	tprintf("RIP: sent %lu rcvd %lu reqst %lu resp %lu unk %lu refused %lu\n",
	 Rip_stat.output, Rip_stat.rcvd, Rip_stat.request, Rip_stat.response,
	 Rip_stat.unknown,Rip_stat.refusals);
	if(Rip_list != NULLRL){
		tputs("Active RIP output interfaces:\n");
		tputs("Dest Addr       Interval Split\n");
		for(rl=Rip_list; rl != NULLRL; rl = rl->next){
			if(tprintf("%-16s%-9lu%-6u\n",
			 inet_ntoa(rl->dest),rl->interval,
			 !!(rl->flags&RIP_SPLIT)) == EOF)
				break;
		}
	}
	if(Rip_refuse != NULLREF){
		tputs("Refusing announcements from gateways:\n");
		for(rfl=Rip_refuse; rfl != NULLREF;rfl = rfl->next){
			if(tprintf("%s\n",inet_ntoa(rfl->target)) == EOF)
				break;
		}
	}
	return 0;
}

int
doriptrace(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	return setshort(&Rip_trace,"RIP tracing",argc,argv);
}

int
doripttl(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	return setlong(&Rip_ttl,"RIP route ttl",argc,argv);
}
int
doripmerge(argc,argv,p)
int argc;
char *argv[];
void *p OPTIONAL;
{
	return setbool(&Rip_merge,"RIP merging",argc,argv);
}
