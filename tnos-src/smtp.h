#ifndef	_SMTP_H
#define	_SMTP_H

#define SMTPTRACE			/* enable tracing for smtp */
#define MAXSESSIONS	10		/* most connections allowed */
#define JOBNAME		13		/* max size of a job name with null */
#define	LINELEN		256
#define PLINELEN    256
#define RLINELEN	512
#define TLINELEN    1024
#define SLINELEN    64
#define MBOXLEN		8		/* max size of a mail box name */

/* types of address used by smtp in an address list */
#define BADADDR		0
#define LOCAL		1
#define DOMAIN		2
#define NNTP_GATE	3

/* a list entry */
struct list {
	struct list *next;
	char *val;
	char *orig;
	char type;
};

/* Per-session control block  used by smtp server */
struct smtpsv {
	int s;			/* the socket for this connection */
	char *system;		/* Name of remote system */
	char *from;		/* sender address */
	char *sender;		/* actual original sender */
	struct list *to;	/* Linked list of recipients */
	char *bid;		/* BID if any */
	int dupbid;		/* indicates a duplicate bid */
#ifdef TRANSLATE
	int translated;
#endif
	FILE *data;		/* Temporary input file pointer */
};

/* used by smtpcli as a queue entry for a single message */
struct smtp_job {
	struct 	smtp_job *next;	/* pointer to next mail job for this system */
	char	jobname[9];	/* the prefix of the job file name */
	long	len;		/* length of file */
	char	*from;		/* address of sender */
	struct list *to;	/* Linked list of recipients */
};

/* control structure used by an smtp client session */
struct smtpcli {
	int 	s;		/* connection socket */
	int32	ipdest;		/* address of forwarding system */
	char	*destname;	/* domain address of forwarding system */
	char	*wname;		/* name of workfile */
	char	*tname;		/* name of data file */
	char	buf[LINELEN];	/* Output buffer */
	char	cnt;		/* Length of input buffer */
	FILE	*tfile;
	struct	smtp_job *jobq;
	struct	list 	*errlog;	
	int lock;		/* In use */
};

/* smtp server routing mode */
#define	QUEUE	1

#define	NULLLIST	(struct list *)0
#define	NULLSMTPSV	(struct smtpsv *)0
#define	NULLSMTPCLI	(struct smtpcli *)0
#define NULLJOB		(struct smtp_job *)0

extern int Smtpmode;
extern const char *Mailspool;
extern const char *Maillog;
extern const char *Mailqdir;		/* Outgoing spool directory */
extern const char *Routeqdir;	/* spool directory for a router program */
extern const char *Mailqueue;	/* Prototype of work file */
extern const char *Maillock;		/* Mail system lock */
extern const char *Alias;		/* File of local aliases */
extern const char *Group;		/* File of local groups */

/* In smtpserv.c: */
char *ptime __ARGS((long *t));
long get_msgid __ARGS((int));
char *getname __ARGS((char *cp));
int validate_address __ARGS((const char *s));
int queuejob __ARGS((FILE *dfile,char *host,struct list *to,const char *from));
struct list *addlist __ARGS((struct list **head,const char *val,int type,const char *orig));
int mdaemon __ARGS((FILE *data,const char *to,struct list *lp,int bounce));

/* In smtpcli.c: */
void smtptick __ARGS((void *t));
int mlock __ARGS((const char *thedir,char *id));
int rmlock __ARGS((const char *thedir,char *id));
void del_list __ARGS((struct list *lp));
int32 mailroute __ARGS((char *dest));
extern const char *Months[];

#endif	/* _SMTP_H */

