/*
 *                   XSPAWN
 *                Version 1.33
 *  (C) Copyright 1990 Whitney Software, Inc.
 *             All Rights Reserved
 */

#include <stdio.h>
#include "xspawnp.h"

#if !defined(_lint)
static char rcsid[] OPTIONAL = "$Id: xspawnvp.c,v 1.7 1996/08/29 12:11:16 root Exp root $";
#endif

int xspawnvp( modeflag, path, argv )
int modeflag;                    /* execution mode for parent process */
char *path;                      /* file to be executed */
char *argv[];                    /* array of pointers to arguments */
{
    return( xspawnvpe( modeflag, path, argv, NULL ));
}
