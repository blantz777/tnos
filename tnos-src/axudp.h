#ifndef	_AXUDP_H_
#define	_AXUDP_H_

/*
 * New AXUDP interface for TNOS software
 * March, 2001, VE4KLM (Maiko Langelaar)
 */

#define	MAXUDPLINKS	5

/*
 * Some information we need to keep track off for AXUDP interfaces
 *
 * ipaddr - IP address of the 'other end', the destination
 * source - UDP source port
 * dest - UDP destination port
 */

typedef struct udpcfgax {

	uint32 ipaddr;
	int	source;
	int	dest;

} AXUDPCFG;

extern int axudp_frame (struct udp*);
extern void axudp_input (struct iface*, struct mbuf*, struct ip*);
extern int axudp_attach (int argc, char *argv[], void *p);

#endif

