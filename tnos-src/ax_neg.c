#include "lapb.h"
#ifdef AXNEGOTIATION

#if !defined(_lint) && !defined(MSDOS)
static char rcsid[] OPTIONAL = "$Id: ax_neg.c,v 1.4 1996/06/22 18:20:37 root Exp root $";
#endif



void AXNegotiation_request (axp, data, size)
struct ax25_cb *axp OPTIONAL;
unsigned char *data OPTIONAL;
int size OPTIONAL;
{
	tcmdprintf ("Negotiation request frame seen!\n");
}


void AXNegotiation_reply (axp, data, size)
struct ax25_cb *axp OPTIONAL;
unsigned char *data OPTIONAL;
int size OPTIONAL;
{
	tcmdprintf ("Negotiation reply frame seen!\n");
}


#endif /* AXNEGOTIATION */

