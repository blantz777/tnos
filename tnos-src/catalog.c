#include "global.h"

#if !defined(_lint)
static char rcsid[] OPTIONAL = "$Id: catalog.c,v 1.15 2001/06/17 19:15:56 brian Exp $";
#endif

#ifdef CATALOG
#include "files.h"

char * catalog (int base, int theindex);
int catalog_check (void);
extern unsigned long filelength (int);

static FILE *strfp = NULLFILE;

char *
catalog (base, theindex)
int base, theindex;
{
static char stringbuf[256];
long seekto;

	stringbuf[0] = 0;
	do	{
		if (!strfp)	{
			if ((strfp = fopen (CATALOGfile, READ_BINARY)) == NULLFILE)	{
				(void) fprintf (stderr, "\n\r\n\007Can't open catalog file '%s'!\n", CATALOGfile);
				(void) fflush (stderr);
				kpause (__FILE__, __LINE__, 10000);
				where_outta_here (0, "catalog");
			}
		}

		seekto = base + theindex;
		seekto *= 256;
		if (fseek (strfp, seekto, SEEK_SET))
			/* file seems to have been closed behind out backs! */
			strfp = NULLFILE;
	} while (!strfp);

	(void) fread (stringbuf, 1, 256, strfp);
	return (stringbuf);
}

int
catalog_check (void)
{
char *vers, *cp;

	vers = catalog (0, 0);
	cp = strstr (&vers[1], "TNOS");
	if (!cp || (filelength(fileno(strfp)) % 256L) != 0L)
		return -1;
	cp += 5;
	if (strncmp (VERSION, cp, strlen(VERSION)))
		return 1;
	else
		return 0;
}

#endif
