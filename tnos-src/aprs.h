#ifndef	_APRS_H_
#define	_APRS_H_

#include "udp.h"

#ifdef	APRSD
extern int aprsd_frame (struct udp *udp);
extern void aprsd_torf (struct iface *iface, struct mbuf *bp, struct ip *ip);
extern int aprs_processing (struct ax25 *hdr, struct mbuf *bp);
#endif


#endif
