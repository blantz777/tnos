#include "lapb.h"
#ifdef AXNEGOTIATION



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

