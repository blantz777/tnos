
#ifndef CATALOG_H
#define CATALOG_H

/*
 * Catalog header file for TNOS 2.40
 *
 * Built on Mon May 14 13:57:06 2001
 *
 * Do NOT modify this file!
 *
 * Instead, properly modify the 'catalog.dat' file and execute 'buildcat'
 *
 */

/* Padding each file to a multiple of 10 */

#define arpcmd_catalog 1
	/* There are 3 available strings in arpcmd.c - filled with padding */
#define ax25cmd_catalog 10
	/* There are 8 available strings in ax25cmd.c - filled with padding */
#define fbbfwd_catalog 60
	/* There are 4 available strings in fbbfwd.c - filled with padding */
#define forward_catalog 100
	/* There are 6 available strings in forward.c - filled with padding */
#define ftpserv_catalog 130
	/* There are 7 available strings in ftpserv.c - filled with padding */
#define fwdcmd_catalog 180
#define icmpcmd_catalog 210
#define ipcmd_catalog 220
	/* There are 8 available strings in ipcmd.c - filled with padding */
#define lzhuf_catalog 240
	/* There are 4 available strings in lzhuf.c - filled with padding */
#define mailbox_catalog 250
	/* There are 9 available strings in mailbox.c - filled with padding */
#define mailbox2_catalog 310
	/* There are 8 available strings in mailbox2.c - filled with padding */
#define nntpserv_catalog 390
	/* There are 1 available strings in nntpserv.c - filled with padding */
#define pbbscmd_catalog 430
	/* There are 9 available strings in pbbscmd.c - filled with padding */
#define pc_catalog 500
	/* There are 5 available strings in pc.c - filled with padding */
#define pppcmd_catalog 520
	/* There are 6 available strings in pppcmd.c - filled with padding */
#define tcpcmd_catalog 530
	/* There are 4 available strings in tcpcmd.c - filled with padding */
#define xfwd_catalog 560


char * catalog (int base, int theindex);
int catalog_check (void);

#endif /* CATALOG_H */

/* File complete */
