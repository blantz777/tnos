
#ifndef CATALOG_H
#define CATALOG_H

/*
 * Catalog header file for TNOS 2.20a1
 *
 * Built on Tue Sep  3 21:36:55 1996
 *
 * Do NOT modify this file!
 *
 * Instead, properly modify the 'catalog.dat' file and execute 'buildcat'
 *
 */

#define arpcmd_catalog 1
#define ax25cmd_catalog 7
#define fbbfwd_catalog 49
#define forward_catalog 85
#define ftpserv_catalog 107
#define fwdcmd_catalog 150
#define icmpcmd_catalog 180
#define ipcmd_catalog 190
#define lzhuf_catalog 202
#define mailbox_catalog 208
#define mailbox2_catalog 259
#define nntpserv_catalog 331
#define pbbscmd_catalog 367
#define pc_catalog 423
#define pppcmd_catalog 438
#define tcpcmd_catalog 442
#define xfwd_catalog 468


char * catalog (int base, int theindex);
int catalog_check (void);

#endif /* CATALOG_H */

/* File complete */
