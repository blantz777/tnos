#include "lapb.h"
#ifdef AXNEGOTIATION

#if !defined(_lint)
static char rcsid[] OPTIONAL = "$Id: ax_neg.c,v 1.5 1996/08/29 12:11:16 root Exp root $";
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

