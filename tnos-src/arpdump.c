/* ARP packet tracing routines
 * Copyright 1991 Phil Karn, KA9Q
 */
#include <stdio.h>
#include "global.h"
#include "mbuf.h"
#include "arp.h"
#include "netuser.h"
#include "trace.h"

void
arp_dump(fp,bpp)
FILE *fp;
struct mbuf **bpp;
{
	struct arp arp;
	struct arp_type *at;
	int is_ip = 0;
	char tmp[25];

	if(bpp == NULLBUFP || *bpp == NULLBUF)
		return;
	traceprintf(fp,"ARP: len %d",len_p(*bpp));
	if(ntoharp(&arp,bpp) == -1){
		traceprintf(fp," bad packet\n");
		return;
	}
	if(arp.hardware < NHWTYPES)
		at = &Arp_type[arp.hardware];
	else
		at = NULLATYPE;

	/* Print hardware type in Ascii if known, numerically if not */
	traceprintf(fp," hwtype %s",smsg(Arptypes,NHWTYPES,arp.hardware));

	/* Print hardware length only if unknown type, or if it doesn't match
	 * the length in the known types table
	 */
	if(at == NULLATYPE || (int16)arp.hwalen != at->hwalen)
		traceprintf(fp," hwlen %u",arp.hwalen);

	/* Check for most common case -- upper level protocol is IP */
	if(at != NULLATYPE && arp.protocol == at->iptype){
		traceprintf(fp," prot IP");
		is_ip = 1;
	} else {
		traceprintf(fp," prot 0x%x prlen %u",arp.protocol,arp.pralen);
	}
	switch(arp.opcode){
	case ARP_REQUEST:
		traceprintf(fp," op REQUEST");
		break;
	case ARP_REPLY:
		traceprintf(fp," op REPLY");
		break;
	case REVARP_REQUEST:
		traceprintf(fp," op REVERSE REQUEST");
		break;
	case REVARP_REPLY:
		traceprintf(fp," op REVERSE REPLY");
		break;
	default:
		traceprintf(fp," op %u",arp.opcode);
		break;
	}
	traceprintf(fp,"\n");
	traceprintf(fp,"sender");
	if(is_ip)
		traceprintf(fp," IPaddr %s",inet_ntoa(arp.sprotaddr));
	traceprintf(fp," hwaddr %s\n",at->format(tmp,arp.shwaddr));

	traceprintf(fp,"target");
	if(is_ip)
		traceprintf(fp," IPaddr %s",inet_ntoa(arp.tprotaddr));
	traceprintf(fp," hwaddr %s\n",at->format(tmp,arp.thwaddr));
}

