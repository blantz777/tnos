#ifndef _MAIN_H
#define _MAIN_H

#ifndef _PROC_H
#include "proc.h"
#endif

#ifndef _GLOBAL_H
extern char Badhost[];
extern char *Hostname;
extern char Nospace[];			/* Generic malloc fail message */
#endif
extern char Version2[];

extern struct proc *Cmdpp;
#ifndef UNIX
extern struct proc *Display;
#endif
extern int main_exit;			/* from main program (flag) */

#endif /* _MAIN_H */
