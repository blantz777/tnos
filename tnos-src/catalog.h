
#ifndef CATALOG_H
#define CATALOG_H

/*
 * Catalog header file for TNOS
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
#define icmpcmd_catalog 179
#define ipcmd_catalog 189
#define lzhuf_catalog 201
#define mailbox_catalog 207
#define mailbox2_catalog 258
#define mboxcmd_catalog 330
#define nntpserv_catalog 384
#define pc_catalog 420
#define pppcmd_catalog 435
#define tcpcmd_catalog 439
#define xfwd_catalog 465


char * catalog __ARGS((int base, int theindex));
int catalog_check __ARGS((void));

#endif /* CATALOG_H */

/* File complete */
