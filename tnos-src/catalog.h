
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
#define forward_catalog 83
#define fwdcmd_catalog 105
#define icmpcmd_catalog 134
#define ipcmd_catalog 144
#define lzhuf_catalog 156
#define mailbox_catalog 162
#define mailbox2_catalog 211
#define mboxcmd_catalog 283
#define nntpserv_catalog 337
#define pc_catalog 367
#define pppcmd_catalog 382
#define tcpcmd_catalog 386


char * catalog __ARGS((int base, int theindex));

#endif /* CATALOG_H */

/* File complete */
