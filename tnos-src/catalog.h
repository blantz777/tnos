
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
#define fwdcmd_catalog 107
#define icmpcmd_catalog 136
#define ipcmd_catalog 146
#define lzhuf_catalog 158
#define mailbox_catalog 164
#define mailbox2_catalog 215
#define mboxcmd_catalog 287
#define nntpserv_catalog 342
#define pc_catalog 372
#define pppcmd_catalog 387
#define tcpcmd_catalog 391


char * catalog __ARGS((int base, int theindex));

#endif /* CATALOG_H */

/* File complete */
