/* ARCNET trace routines
 * Copyright 1990 Russ Nelson
 */

#include "global.h"
#include "mbuf.h"
#include "arcnet.h"
#include "trace.h"

#if !defined(_lint) && !defined(MSDOS)
static char rcsid[] OPTIONAL = "$Id: arcdump.c,v 1.7 1996/06/22 22:45:24 root Exp root $";
#endif

void
arc_dump (fp, bpp, check)
FILE *fp;
struct mbuf **bpp;
int check;	/* Not used */
{
struct arc ahdr;
char s[20],d[20];

	ntoharc (&ahdr,bpp);
	parc (s, ahdr.source);
	parc (d, ahdr.dest);
	traceprintf (fp, "Arcnet: len %u %s->%s", ARCLEN + len_p(*bpp), s, d);

	switch (uchar(ahdr.type))	{
		case ARC_IP:
			traceprintf (fp," type IP\n");
			ip_dump (fp, bpp, 1);
			break;
		case ARC_ARP:
			traceprintf (fp, " type ARP\n");
			arp_dump (fp, bpp);
			break;
		default:
			traceprintf (fp, " type 0x%x\n", ahdr.type);
			break;
	}
}


int
arc_forus (iface, bp)
struct iface *iface;
struct mbuf *bp;
{
	return 1;
}

