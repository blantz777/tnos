/* Configuration file for switch.wb0mpq.ampr.org */

#ifndef	_CONFIG_H
#define	_CONFIG_H

/* Software options */
#undef	MAILBOX		1	/* Include SM0RGV mailbox server */
#undef	NNTP		1	/* Netnews client */
#define	SERVERS		1	/* Include TCP servers */
#define	TRACE		1	/* Include packet tracing code */
#undef	RIP		1	/* Include RIP routing */
#define	HOPCHECK	1	/* IP path tracing command */
#undef	DIALER		1	/* SLIP redial code */
#undef	NRS		1	/* NET/ROM async interface */
#undef	NETROM		1	/* NET/ROM network support */
#undef	LZW		1	/* LZW-compressed sockets */
#undef	SLIP		1	/* Serial line IP on built-in ports */
#undef PPP		1	/* Point-to-Point Protocol code */
#undef VJCOMPRESS	1	/* Van Jacobson TCP compression for SLIP */

/* Software tuning parameters */
#define	MTHRESH		8192	/* Default memory threshold */
#define	NROWS		25	/* Number of rows on screen */
#define	NIBUFS		5	/* Number of interrupt buffers */
#define	IBUFSIZE	2048	/* Size of interrupt buffers */
#define	NSESSIONS	10	/* Number of interactive clients */
#define DEFNSOCK	40	/* Default number of sockets */

/* Hardware driver options */
#undef	ARCNET		1	/* ARCnet via PACKET driver */
#undef	PC_EC		1	/* 3-Com 3C501 Ethernet controller */
#undef	KISS		1	/* KISS TNC code */
#define	HS		1	/* High speed (56kbps) modem driver */
#undef	HAPN		1	/* Hamilton Area Packet Network driver code */
#undef	EAGLE		1	/* Eagle card driver */
#undef	PI		1	/*  PI card driver */
#define	PACKET		1	/* FTP Software's Packet Driver interface */
#undef	PC100		1	/* PAC-COM PC-100 driver code */
#undef	APPLETALK	1	/* Appletalk interface (Macintosh) */
#undef	DRSI		1	/* DRSI PCPA slow-speed driver */
#undef	SCC		1	/* PE1CHL generic scc driver */
#undef	ASY		1	/* Asynch driver code */
#undef	SLFP		1	/* SLFP packet driver class supported */

#if defined(NRS)
#undef	NETROM
#define	NETROM		1	/* NRS implies NETROM */
#endif

#if (defined(HS)||defined(NETROM)||defined(KISS)||defined(HAPN)||defined(EAGLE)||defined(PC100)||defined(PI))
#define	AX25		1	/* AX.25 subnet code */
#endif

#if (defined(ARCNET) || defined(SLFP))
#undef	PACKET
#define	PACKET		1	/* FTP Software's Packet Driver interface */
#endif

#if (defined(PC_EC) || defined(PACKET))
#define	ETHER	1		/* Generic Ethernet code */
#endif

#endif	/* _CONFIG_H */
