#include "global.h"
#include "config.h"
#define CATALOG 1
#include "files.h"

char * catalog __ARGS((int base, int theindex));


char *
catalog (base, theindex)
int base, theindex;
{
static FILE *strfp = NULLFILE;
static char stringbuf[256];
long seekto;

	stringbuf[0] = 0;
	if (!strfp)	{
		if ((strfp = fopen (CATALOGfile, READ_BINARY)) == NULLFILE)	{
			printf ("Can't open catalog file '%s'!\n", CATALOGfile);
			where_outta_here (0, "catalog");
		}
	}

	seekto = base + theindex;
	seekto *= 256;
	fseek (strfp, seekto, SEEK_SET);
	fread (stringbuf, 1, 256, strfp);
	return (stringbuf);
}

