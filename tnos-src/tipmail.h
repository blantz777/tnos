#ifndef _TIPMAIL_H
#define _TIPMAIL_H

static struct tipcb {
	struct tipcb *next;
	struct proc *proc;
	struct proc *in;
	struct iface *iface;
	struct timer timer;
	int (*rawsave) __ARGS((struct iface *,struct mbuf *));
	int s;
	int echo;
	char keep;
	char modem;
	char firstwarn;
        char raw;
	int asy_dev;
	unsigned default_timeout;
	unsigned timeout;
} *Tiplist;
#define NULLTIP (struct tipcb *)0

int tipstart __ARGS((int argc,char *argv[],void *p));
int tip0 __ARGS((int argc,char *argv[],void *p));
int telnet0 __ARGS((int argc,char *argv[],void *p));
int telnet1 __ARGS((int argc,char *argv[],void *p));


#endif /* _TIPMAIL_H */

