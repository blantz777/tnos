#ifndef _FORWARD_H
#define _FORWARD_H

#ifndef _MAILBOX_H
#include "mailbox.h"
#endif

#include "fwdparse.h"


/* Defines for the ax.25 forwarding code           */
/* This was moved from the mailbox.h include file. */

/* In forward.c: */
int dorevfwd __ARGS((int argc,char *argv[],void *p));
int dombtimer __ARGS((int argc,char *argv[],void *p));
int dombkick __ARGS((int argc,char *argv[],void *p));
int dofbbfwd __ARGS((int argc,char *argv[],void *p));
char *fwd_bbsname __ARGS((struct mbx *m));

#ifdef FBBFWD
/* FBB Packet   */
struct fbbpacket {
     int    number;          /* Message number in mail area.                   */
     int    accept;          /* NotActive = 0 / Reject(-) = 1                  */
                             /* Accept(+) = 2 / Defer(=)  = 3                  */
     char   fbbcmd[3];       /* FB ( FA when compression is added )            */
     char   type;            /* (B)ulletin, (P)ersonal, (T)raffic/NTS          */
     char   bid[15];         /* Hold makecl() modified bid.                    */
     char   *sline;          /* bufptr that holds the bbs send command         */
                             /* used to enter a message onto the system.       */
     char   *rewrite_to;     /* Place to keep the new, ( via rewrite() to info */
     char   *to;
     char   *from;
     char   *messageid;
     char   *area;
     char   *subject;
     int    size;
     FILE   *fwdfile;
     long   fwdfilesize;
     long   fwdfileindex;
};

/* A forward entry */
struct fwd {
    struct mbx *m;
    char bid[15];
    char subject[80];
    FILE *fwdfile;
    long fwdfileindex;
#ifdef FBBFWD
    char                *tmpBuffer;
    struct fbbpacket    *msglst;
    char                savefsline[MBXLINE+1];
    char                line[MBXLINE+1];
    char                iFile[132];
    char                oFile[132];
    struct lzhufstruct  *lzhuf;
#endif
};

#endif


/* A Forwarding BBS */
struct bbs      {
        char name[FWDBBSLEN];
        char processed;
};


#ifdef FBBCMP
#include "lzhuf.h"
#endif

#endif  /* FORWARD_H */
