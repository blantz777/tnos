/* @(#) $Header: /opt3/src/tnos/RCS/bldsaddr.h,v 1.1 1996/05/05 04:49:58 root Exp root $ */

#ifndef _BUILDSADDR_H
#define _BUILDSADDR_H

/* In buildsaddr.c: */
struct sockaddr *build_sockaddr(const char *name, int *addrlen);

#endif  /* _BUILDSADDR_H */
