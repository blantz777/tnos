#ifndef _REJECT_H
#define _REJECT_H


#define REJ_NO		0	/* message didn't match any entry in reject.dat */
#define REJ_REJECT	1	/* message is to be rejected. For directly received
				 * SMTP messages, it gets marked as deleted */
#define REJ_HOLD	2	/* hold this message */
#define REJ_LOCALHOLD	3	/* hold this message, if generated locally
				 * only in affect in dosend(), if not a BBS
				 * or in smtp server, if address@ourhostname */
#define REJ_DEFER	4	/* no affect in dosend()
				 * in xfwd'ing, acts as REJ_REJECT */
#define REJ_ACCEPT	0	/* accept this message */


#endif
