#ifndef _GLOBAL_H
#define	_GLOBAL_H

#if defined(__cplusplus) || defined(__STDC__)
#undef PROTOTYPES
#define PROTOTYPES 1
#endif

#ifndef UNIX
#define tcmdprintf printf
#define OPTIONAL
#endif

#ifdef __cplusplus
#define private j_private
#define public j_public
#define protected j_protected
#define class j_class
#define virtual j_virtual
#define new j_new
#define delete j_delete
#define friend j_friend
#endif

/* Global definitions used by every source file.
 * Some may be compiler dependent.
 */

#ifndef _STDIO_H
#include <stdio.h>
#endif
#undef  _STDIO_H_
#define _STDIO_H_	1
#ifndef _STDLIB_H
#include <stdlib.h>
#endif
#undef  _STDLIB_H_
#define _STDLIB_H_
#ifndef _STRING_H
#include <string.h>
#endif
#undef  _STRING_H_
#define _STRING_H_	1

#if	defined(__TURBOC__) || defined(__STDC__) || defined(LATTICE)
#define	ANSIPROTO	1
#endif

#ifdef UNIX
#define O_BINARY 0
#define cdecl
#define _Cdecl
#define far
#define _FAR
#define near
#define _NEAR
#ifndef _SYS_TYPES_H
/*lint -save -e10 -e19 */
#include <sys/types.h>
/*lint -restore */
#endif
#else
typedef long off_t;
#endif

/*lint -save -e553 */
/* Distinguish between Turbo C 2.0, and TC++ v1.0 and Borland C++ 2.0,3.0,3.1 */
#if defined(__TURBOC__) && __TURBOC__ >= 0x0295 && __TURBOC__ < 0x0300
#define __BORLANDC__ 0x0100     /* Pretend we're Borland C */
/* Turbo C++ 1.0x is confused about some structures whose addresses are
	passed as arguments.  We kludge something here to fix it...wa7tas
	We use "-stu" to ignore the Warning: Undefined structure 'xxx' messages.
*/
/*lint -restore */
#pragma warn -stu
extern struct ax25_cb;
extern struct iface;
extern struct ip;
extern struct mbx;
extern struct mbuf;
extern struct nr4cb;
extern struct session;
#endif

/* Distinguish between Turbo C 2.0, and Borland C++ 2.0,3.0,3.1 */
#if defined(__TURBOC__) && defined(__BORLANDC__)
#define DFAR far
#else
#define DFAR
#endif

#ifndef __ARGS
#ifdef  ANSIPROTO
#define __ARGS(x)       x
#ifdef __GNUC__
#define __FARGS(x) x
#else
#define __FARGS(x) ()
#endif
#else
#define __ARGS(x)       ()
#define __FARGS(x) ()
#endif
#endif

#ifndef __STR
#define __STR(x)	catalog(CAT, x)
#endif


#if	!defined(AMIGA) && (defined(LATTICE) || defined(MAC) || defined(__TURBOC__))
/* These compilers require special open modes when reading binary files.
 *
 * "The single most brilliant design decision in all of UNIX was the
 * choice of a SINGLE character as the end-of-line indicator" -- M. O'Dell
 *
 * "Whoever picked the end-of-line conventions for MS-DOS and the Macintosh
 * should be shot!" -- P. Karn's corollary to O'Dells' declaration
 */
#define	READ_BINARY	"rb"
#define	WRITE_BINARY	"wb"
#define	APPEND_BINARY	"ab+"
#define	READ_TEXT	"rt"
#define	WRITE_TEXT	"wt"
#define	APPEND_TEXT	"at+"
#define UPDATE_TEXT	"rt+"
#define CREATE_TEXT	"wt+"

#else

#define	READ_BINARY	"r"
#define	WRITE_BINARY	"w"
#define	APPEND_BINARY	"a+"
#define	READ_TEXT	"r"
#define	WRITE_TEXT	"w"
#define	APPEND_TEXT	"a+"
#define UPDATE_TEXT	"r+"
#define CREATE_TEXT	"w+"

#endif

/* These two lines assume that your compiler's longs are 32 bits and
 * shorts are 16 bits. It is already assumed that chars are 8 bits,
 * but it doesn't matter if they're signed or unsigned.
 */
typedef long int32;		/* 32-bit signed integer */
typedef unsigned long uint32;	/* 32-bit unsigned integer */
typedef unsigned short int16;	/* 16-bit unsigned integer */
typedef unsigned char byte_t;	/*  8-bit unsigned integer */
#define	uchar(x) ((unsigned char)(x))
#define	MAXINT16 65535		/* Largest 16-bit integer */
#ifdef __GNUC__
#define MAXINT32 4294967295UL    /* Largest 32-bit integer */
#else
#define MAXINT32 4294967295L    /* Largest 32-bit integer */
#endif
#define	NBBY	8		/* 8 bits/byte */

#define	HASHMOD	7		/* Modulus used by hash_ip() function */

/* The "interrupt" keyword is non-standard, so make it configurable */
#if	defined(__TURBOC__) && defined(MSDOS)
#define	INTERRUPT	void interrupt
#else
#define	INTERRUPT	void
#endif

/* Note that these definitions are on by default if none of the Turbo-C style
 * memory model definitions are on; this avoids having to change them when
 * porting to 68K environments.
 */
#if	!defined(__TINY__) && !defined(__SMALL__) && !defined(__MEDIUM__)
#define	LARGEDATA	1
#endif

#if	!defined(__TINY__) && !defined(__SMALL__) && !defined(__COMPACT__)
#define	LARGECODE	1
#endif

/* Since not all compilers support structure assignment, the ASSIGN()
 * macro is used. This controls how it's actually implemented.
 */
#ifdef	NOSTRUCTASSIGN	/* Version for old compilers that don't support it */
#define	ASSIGN(a,b)	memcpy((char *)&(a),(char *)&(b),sizeof(b));
#else			/* Version for compilers that do */
#define	ASSIGN(a,b)	((a) = (b))
#endif

/* Define null object pointer in case stdio.h isn't included */
#ifndef	NULL
/* General purpose NULL pointer */
#define	NULL (void *)0
#endif
#define	NULLCHAR (char *)0	/* Null character pointer */
#define	NULLCHARP (char **)0	/* Null character pointer pointer */
#define	NULLINT	(int *)0	/* Null integer pointer */
#ifdef __GNUC__
#define NULLFP(x)  (int (*)x)0
#define NULLVFP(x) (void (*)x)0
#else
#define NULLFP(x)  (int (*)())0   /* Null pointer to function returning int */
#define NULLVFP(x) (void (*)())0  /* Null pointer to function returning void */
#endif
#define	NULLVIFP (INTERRUPT (*)())0
#define	NULLFILE (FILE *)0	/* Null file pointer */

/* standard boolean constants */
#define FALSE 0
#define TRUE 1
#define NO 0
#define YES 1

#define CTLA 0x1
#define CTLB 0x2
#define CTLC 0x3
#define CTLD 0x4
#define CTLE 0x5
#define CTLF 0x6
#define CTLG 0x7
#define CTLH 0x8
#define CTLI 0x9
#define CTLJ 0xa
#define CTLK 0xb
#define CTLL 0xc
#define CTLM 0xd
#define CTLN 0xe
#define CTLO 0xf
#define CTLP 0x10
#define CTLQ 0x11
#define CTLR 0x12
#define CTLS 0x13
#define CTLT 0x14
#define CTLU 0x15
#define CTLV 0x16
#define CTLW 0x17
#define CTLX 0x18
#define CTLY 0x19
#define CTLZ 0x1a

#define	BELL	CTLG
#define	BS	CTLH
#define	TAB	CTLI
#define	LF	CTLJ
#define	FF	CTLL
#define	CR	CTLM
#define	XON	CTLQ
#define	XOFF	CTLS
#define	ESC	0x1b
#define	DEL	0x7f

#ifdef UNIX
#ifdef BSD_RANDOM
#define SRANDOM(n) srandom(n)
#define RANDOM(n) ((int) (random() * (n)))
#else
#ifdef sun
extern double drand48();
#endif
#define SRANDOM(n) srand48(n)
#define RANDOM(n) ((int) (drand48() * (n)))
#endif
#else
#define RANDOM(n) random(n)
#endif

#ifdef UNIX
/* !@#$%&* DOS quote-C-unquote dialects! ++bsa */
#define strcmpi strcasecmp
#define stricmp strcasecmp
#define strncmpi strncasecmp
#define strnicmp strncasecmp
/* and work around a collision which is currently making me drop core... */
#define tputs j_tputs
/* some older systems lack strtoul(); we'll just have to hope this is okay */
#ifdef NO_STRTOUL
#define strtoul(s,cp,b) ((unsigned long) strtol((s),(cp),(b)))
#endif
/* minimal malloc checking is done, so intercept free() */
#undef free
/*lint -save -e652 */
#define free j_free
/*lint -restore */
#ifdef J_FREE_HACK
void j_free __ARGS((void *));
#else
void j_free __ARGS((const void *));
#endif
#endif
int tputs __ARGS((const char *s));

/* string equality shorthand */
#define STREQ(x,y) (strcmp(x,y) == 0)

/* Extract a short from a long */
#define	hiword(x)	((int16)((x) >> 16))
#define	loword(x)	((int16)(x))

/* Extract a byte from a short */
#define	hibyte(x)	((unsigned char)((x) >> 8))
#define	lobyte(x)	((unsigned char)(x))

/* Extract nibbles from a byte */
#define	hinibble(x)	(((x) >> 4) & 0xf)
#define	lonibble(x)	((x) & 0xf)

#ifdef UNIX
/* Unix doesn't need x86 cruft */
#define MK_FP(seg,off) ((void *) (seg))
#define FP_SEG(p) ((unsigned long) (p))
#endif

/* Various low-level and miscellaneous functions */
#ifdef UNIX
/* internal functions that must be hidden */
#define alarm j_alarm
#define mspause j_pause
int j_pause __ARGS((int32 ms));
#else
int mspause __ARGS((int32 ms));
#endif
#if 0
int tcmdprintf __ARGS((const char *, ...))
#ifdef __GNUC__
    __attribute__ ((format (printf, 1, 2)))
#endif
    ;
#ifdef fileno
#ifdef __GNUC__
    __attribute__ ((format (printf, 2, 3)))
#endif
    ;
int tfprintf __ARGS ((FILE *,const char *,...))
#ifdef __GNUC__
    __attribute__ ((format (printf, 2, 3)))
#endif
    ;
#endif
#endif
#ifndef UNIX
unsigned long availmem __ARGS((void));
#endif
void *callocw __ARGS((unsigned nelem,unsigned size));
#ifndef UNIX
int32 clock __ARGS((void));
#endif
int dirps __ARGS((void));
#ifdef UNIX
#define getopt j_getopt
#define	optind j_optind
#define opterr j_opterr
/* not sure how NOS will work with the GNU one... */
#endif
int getopt __ARGS((int argc,char *argv[],const char *opts));
int atoip __ARGS((char *));
int htoi __ARGS((const char *));
long htol __ARGS((char *));
char *inbuf __ARGS((int16 port,char *buf,int16 cnt));
int16 hash_ip __ARGS((uint32 addr));
int istate __ARGS((void));
void log __ARGS((int s,const char *fmt, ...));
int log2 __ARGS((int16 x));
#ifdef UNIX
#define ltop(l) ((void *) (l))
#else
void *ltop __ARGS((long));
#endif
void *mallocw __ARGS((unsigned nb));
char *outbuf __ARGS((int16 port,char *buf,int16 cnt));
#ifdef UNIX
#define ptol(p) ((long)(p))
#else
long ptol __ARGS((void *));
#endif
void restore __ARGS((int));
void rflush __ARGS((void));
void rip __ARGS((char *));
const char *smsg __ARGS((const char *msgs[],unsigned nmsgs,unsigned n));
int tprintf __ARGS((const char *fmt,...))
#ifdef __GNUC__
    __attribute__ ((format (printf, 1, 2)))
#endif
    ;
int wildmat __ARGS((const char *s,char *p,char **argv));

#ifdef TNOS_68K
#include "osk.h"
#endif

#ifdef UNIX
/* can't do this above, GNU libc defines malloc to gnu_malloc in stdlib.h */
#undef malloc
/*lint -save -e652 */
#define malloc mallocw
/*lint -restore */
#endif

#ifdef UMB
#ifdef malloc
#undef malloc
#endif
#define malloc _malloc
#endif


#ifdef	AZTEC
#define	rewind(fp)	fseek(fp,0L,0);
#endif

#if	defined(__TURBOC__) && defined(MSDOS)
#define movblock(so,ss,do,ds,c)	movedata(ss,so,ds,do,c)
#ifndef outportw
#define outportw outport
#endif
#ifndef inportw
#define inportw inport
#endif

#else

/* General purpose function macros already defined in turbo C */
#ifndef	min
#define	min(x,y)	((x)<(y)?(x):(y))	/* Lesser of two args */
#endif
#ifndef max
#define	max(x,y)	((x)>(y)?(x):(y))	/* Greater of two args */
#endif
#ifdef	MSDOS
#define MK_FP(seg,ofs)	((void far *) \
			(((unsigned long)(seg) << 16) | (unsigned)(ofs)))
#endif
#endif	/* __TURBOC __ */

#ifdef	AMIGA
/* super kludge de WA3YMH */
#ifndef	fileno
#include <stdio.h>
#endif
#define fclose(fp)	amiga_fclose(fp)
extern int amiga_fclose __ARGS((FILE *));
extern FILE *tmpfile __ARGS((void));

extern char *sys_errlist[];
extern int errno;
#endif

#ifdef sun
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

extern char *sys_errlist[];

#define memmove(s,d,l) bcopy((d),(s),(l))
#define strerror(n) sys_errlist[(n)]
#endif

#ifdef BROKE_SPRINTF
#define SPRINTF(x) (int)strlen(sprintf x)
#define VSPRINTF(x) (int)strlen((char *)vsprintf x)
#else
#define SPRINTF(x) sprintf x
#define VSPRINTF(x) vsprintf x
#endif

/* Externals used by getopt */
extern int optind;
extern char *optarg;

#ifndef UNIX
/* Threshold setting on available memory */
extern int32 Memthresh;
#ifndef OPTIONAL
#define OPTIONAL
#endif
#endif

/* System clock - count of ticks since startup */
extern int32 Clock;

/* Various useful standard error messages */
extern char Badhost[];
extern char Badinterface[];
extern char Existingiface[];
extern char Nospace[];
extern char Notval[];
extern char Version[];
extern char Nosversion[];
extern char *Hostname;

/* Your system's end-of-line convention */
extern const char Eol[];

#ifdef UNIX
/* PCs have a few pseudo-"standard" library functions used by NOS */
extern char *stpcpy __ARGS((char *, const char *));		/*lint !e762 */
extern char *strlwr __ARGS((char *));
extern char *strupr __ARGS((char *));
extern char *itoa __ARGS((int, char *, int));
#else
extern void (*Gcollect[]) __ARGS((int));
#endif


/* Your system OS - set in files.c */
extern const char System[];

/* I know this is cheating, but it definitely makes sure that
 * each module has config.h included ! - WG7J
 */
#ifndef _CONFIG_H
#include "config.h"
#endif

#ifdef UNIX
#ifndef _UNIXTM_H
/* this is separate so unix.c can load it without global.h */
#include "unixtm.h"
#endif
#endif

/* in main.c  */
void where_outta_here __ARGS((int resetme, char const *where));

					     
#endif	/* _GLOBAL_H */
