/*lint -e740 */
#include <errno.h>
#define VERSION_FILE_BUILD 1
int doversion (int argc, char *argv[], void *p);
#include "version.c"

#if !defined(_lint) && !defined(MSDOS)
static char _rcsid[] OPTIONAL = "$Id: mkvers.c,v 1.18 1996/07/23 12:27:37 root Exp root $";
#endif

void
#ifdef PROTOTYPES
main (int argc, char *argv[])
#else
main (argc, argv)
int argc;
char *argv[];
#endif
{
char file[256];

	if (argc < 2)	{
		printf ("mkvers: syntax error - no TNOS root directory given\n");
		exit (0);
	}
	puts ("-- Creating new TNOS "VERSION" VersionFile --\n");
	(void) fflush (stdout);

	sprintf (file, "%s/etc/help/version.hlp", argv[1]);
	if (freopen (file, "w", stdout) == NULL)	{
		fprintf (stderr, "mkvers: can't open version file '%s'\n", file);
		exit (errno);
	}
	(void) doversion (0, (char **) 0, (void *) 0);
}
