#ifdef UNIX
/*
 * Word aligned linear buffer checksum routine.  Called from mbuf checksum
 * routine with simple args.  Intent is that this routine may be replaced
 * by assembly language routine for speed if so desired. (On the PC, the
 * replacement is in pcgen.asm.)
 *
 * Copyright 1991 Phil Karn, KA9Q
 */

#if	(defined(MPU8086) || defined(MPU8080) || defined(vax))
#define	IS_LITTLE_ENDIAN	/* Low order bytes are first in memory */
#endif			/* Almost all other machines are big-endian */
#include "global.h"
#include "ip.h"

#if !defined(_lint)
static char rcsid[] OPTIONAL = "$Id: lcsum.c,v 1.8 1996/12/23 20:37:36 root Exp root $";
#endif

/*lint -esym(18,lcsum) */
int16
lcsum(wp,len)
register int16 *wp;
register int16 len;
{
	register int32 sum = 0;
	int16 result;

	while(len-- != 0)
		sum += *wp++;
	result = eac(sum);
#ifdef	IS_LITTLE_ENDIAN
	/* Swap the result because of the (char *) to (int *) type punning */
	result = (int16) (result << 8) | (result >> 8);
#endif
	return result;
}

#endif		/* UNIX */
