/* @(#) $Header: /cvs/tnos/bldsaddr.h,v 1.1 1996/05/05 04:49:58 root Exp $ */

#ifndef _BUILDSADDR_H
#define _BUILDSADDR_H

/* In buildsaddr.c: */
struct sockaddr *build_sockaddr(const char *name, int *addrlen);

#endif  /* _BUILDSADDR_H */
