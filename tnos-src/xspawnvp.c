/*
 *                   XSPAWN
 *                Version 1.33
 *  (C) Copyright 1990 Whitney Software, Inc.
 *             All Rights Reserved
 */

#include <stdio.h>
#include "xspawnp.h"

#if !defined(_lint) && !defined(MSDOS)
static char rcsid[] OPTIONAL = "$Id: xspawnvp.c,v 1.6 1996/06/22 18:20:37 root Exp root $";
#endif

int xspawnvp( modeflag, path, argv )
int modeflag;                    /* execution mode for parent process */
char *path;                      /* file to be executed */
char *argv[];                    /* array of pointers to arguments */
{
    return( xspawnvpe( modeflag, path, argv, NULL ));
}
