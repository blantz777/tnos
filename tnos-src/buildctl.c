/* make executable with the command:
   DOS:
        bcc -ms -DMSDOS buildctl.c \borlandc\lib\wildargs.obj
   LINUX:
	gcc buildctl.c -o buildctl
*/


#include <stdio.h>
#include "ctype.h"
#include <string.h>
#include <stdlib.h>
#ifdef MSDOS
#include <dir.h>
#include <io.h>
#else
#define stricmp strcasecmp
#endif
#define NULLFILE (FILE *) 0
#define NULLCHAR (char *) 0
#define	BM_READ		2

#ifndef _lint
static char rcsid[] OPTIONAL = "$Id: buildctl.c,v 1.14 1996/08/29 12:11:16 root Exp root $";
#endif

#ifdef MSDOS
char const *dirname = ".";
#ifndef __DJGPP__
int newertime (struct ftime *txt, struct ftime *ctl);
#endif
#else
static char const *dirname = NOSDIR;
#endif

typedef unsigned short int16;

void main (int argc, char *argv[]);
static int isarea (char *name);
static void rebuild_one (char *str);

/* a mailbox entry */
struct let {
	long	start;
	long	size;
	long	bid;
	int16	status;
};


/* Returns 1 if name is in the given area file, 0 otherwise */
static int
isarea(char *name)
{
char buf[100], *cp;
FILE *fp;

	sprintf (buf, "%s/etc/areas.sys", dirname);
	if((fp = fopen(buf,"r")) == NULLFILE)
		return 0;
	while(fgets(buf,sizeof(buf),fp) != NULLCHAR) 	{
		/* The first word on each line is all that matters */
		if(isalnum(buf[0])) 	{ /* skip comments */
		        if((cp = strchr(buf,' ')) != NULLCHAR)
				*cp = '\0';
		        /*There could still be a tab before the space ! -WG7J */
			if((cp = strchr(buf,'\t')) != NULLCHAR)
				*cp = '\0';
		        /*This could be a line with just the area name,
		         *ie terminated with 'CR/LF' - WG7J
		         */
		        if((cp = strchr(buf,'\n')) != NULLCHAR)
				*cp = '\0';
		        if(stricmp(name,buf) == 0) {    /* found it */
				fclose(fp);
				return 1;
				}
			}
		}
	fclose(fp);
	return 0;
}


/*lint -save -e550 */
void
rebuild_one (char *str)
{
char *cp;
register FILE *fp, *cfp;
int nextisBID, firstIDline;
char buf[256], buf2[512];
int ispublic, lines;
long last;
struct let l;

	cp = strrchr (str, '/');
	if (!cp)
		cp = strrchr (str, '\\');
	if (!cp)	{
		sprintf (buf2, "%s/spool/mail", dirname);
		sprintf (buf, "%s/control/%s", buf2, str);
		cp = str;
	} else	{
		*cp++ = 0;			
		strcpy (buf2, str);
		sprintf (buf, "%s/control/%s", str, cp);
	}
	if (strstr (buf, ".TXT") || strstr (buf, ".txt"))
		strcpy (&buf[strlen(buf) - 3], "ctl");
	else
		strcat (buf, ".ctl");
	if((cfp = fopen(buf,"wb")) == NULLFILE)	{
		printf ("Can't create control file '%s'\n", buf);
		return;
	}
	sprintf (buf, "%s/%s", buf2, cp);
#if 0
	if (cp)		{
		strcat (buf, "/");
		strcat (buf, cp);
	}
#endif
	if (!strstr (buf, ".TXT") && !strstr (buf, ".txt"))
		strcat (buf, ".txt");
	if ((fp = fopen (buf, "rt")) == NULLFILE)	{
		printf ("Can't open file '%s'\n", buf);
		return;
	}
	firstIDline = nextisBID = 0;
	printf ("Building Control Files for: '%s'\n", buf);
	if ((cp = strstr(buf, ".")) != NULLCHAR)
		*cp = 0;
	ispublic = isarea (buf);
	l.start = last = 0;
	lines = 0;
	while(fgets(buf,sizeof(buf),fp) != NULLCHAR){
		if (!strncmp(buf, "From ", 5))	{
#ifdef MSDOS
			l.size = last - l.start - lines; 
#else
			l.size = last - l.start; 
#endif
			if (l.size)
				fwrite (&l, sizeof(struct let), 1, cfp);

			lines = l.status = 0;
			l.start = last;
			firstIDline = 0;
		}
		lines++;

		/* don't think this next section is necessary. All
		   messages SHOULD have a MSGID line */
		if (!firstIDline && nextisBID && (cp=strstr(buf,"AA")) != NULLCHAR) {
			/*what follows is the message-number*/
			l.bid = atol(cp+2);
			nextisBID = 0;
			firstIDline = 1;
			}

#if 0
		if (!strncmp ("Message-Id: ", buf, 12))	{
			long nerf;
			cp = &buf[12];
			if (*cp == '<')
				cp++;
			nerf = atol(cp);
			if (nerf)
				l.bid = nerf;
		}
#endif
		if (!strncmp ("Received: ", buf, 10))
			nextisBID = 1;
		if (!ispublic && !strncmp ("Status: R", buf, 9))
			l.status = BM_READ;
		last = ftell (fp);
	}
	fclose(fp);
#ifdef MSDOS
	l.size = last - l.start - lines; 
#else
	l.size = last - l.start; 
#endif
	fwrite (&l, sizeof(struct let), 1, cfp);
	fclose(cfp);
}
/*lint -restore */


#if defined(MSDOS) && !defined(__DJGPP__)
int
newertime (struct ftime *txt, struct ftime *ctl)
{
int retval = 1;		/* default to 'yep, it's newer */
int same = 0;

	if ((txt->ft_year <= ctl->ft_year) && (txt->ft_month <= ctl->ft_month)
		&& (txt->ft_day <= ctl->ft_day) && (txt->ft_hour <= ctl->ft_hour))
			retval = 0;
	if ((txt->ft_year == ctl->ft_year) && (txt->ft_month == ctl->ft_month)
		&& (txt->ft_day == ctl->ft_day) && (txt->ft_hour == ctl->ft_hour))
			same = 1;
	if (same && (txt->ft_min > ctl->ft_min))	{
		retval = 1;
		same = 0;
	}
	if (same && (txt->ft_tsec > ctl->ft_tsec))
		retval = 1;
	return (retval);
}
#endif


void
main (int argc, char *argv[])
{
int k = 1; 
#if defined(MSDOS) && !defined(__DJGPP__)
int doit, doall = 0;
char buf[128], *cp;
struct ffblk ff;
struct ftime txt, ctl;
FILE *fp;
long size;
#endif

	if (argc == 1)
#if defined(MSDOS) && !defined(__DJGPP__)
		doall = 1;
	if ((argc > 1) && ((argv[1][0] == '-') || (argv[1][0] == '/')))	{
#else
	{
		fprintf (stderr, "usage: buildctl [-ddirname] <file> [<file> ...]\n");	/*lint !e740 */
		exit (1);
	}
	if (argv[1][0] == '-')	{
#endif
		switch (tolower (argv[1][1]))	{
			case 'd':	if (argv[1][2])		{
						dirname = &argv[1][2];
						k = 2;
						if (argc == 2)
#if defined(MSDOS) && !defined(__DJGPP__)
							doall = 1;
#else
						{
							fprintf (stderr, "usage: buildctl [-ddirname] <file> [<file> ...]\n");	/*lint !e740 */
							exit (1);
						}
#endif
						break;
					}
					/* else fall through */
			default:	printf ("usage: buildctl [-ddirname] [mailfile]\n");
					exit (1);
		}
	}
#if defined(MSDOS) && !defined(__DJGPP__)
	if (!doall)		{
#endif
		for ( ; k < argc; k++)		/*lint !e539 */
			rebuild_one (argv[k]);
#if defined(MSDOS) && !defined(__DJGPP__)
	} else	{
		sprintf(buf,"%s/spool/mail/*.txt", dirname);
		if (findfirst(buf, &ff, 0) == 0) {
			do {
				sprintf (buf, "%s/spool/mail/%s", dirname, ff.ff_name);
				if ((fp = fopen (buf, "r")) == NULL)
					continue;
				(void) getftime (fileno (fp), &txt);
				fseek(fp,0L,2);
				size = ftell(fp);
				fclose (fp);
				if (size == 0L)	{
					(void) remove (buf);
					continue;
				}
				sprintf (buf, "%s/spool/mail/control/%s", dirname, ff.ff_name);
				cp = &buf[strlen(buf) - 3];
				strcpy (cp, "ctl");
				doit = 1;
				fp = fopen (buf, "r");
				if (fp)		{
					(void) getftime (fileno (fp), &ctl);
					fclose (fp);
					doit = newertime (&txt, &ctl);
				}
				if (doit)
					rebuild_one (ff.ff_name);
			} while (findnext(&ff) == 0);
		} else
			printf ("Couldn't find any mail files...\nThis command (without the -d option) must be executed from your\nTNOS root directory\n");

		/* now we remove any ctl files that do not have coresponding txt files */
		sprintf(buf,"%s/spool/mail/control/*.ctl", dirname);
		if (findfirst(buf, &ff, 0) == 0) {
			do {
				sprintf (buf, "%s/spool/mail/%s", dirname, ff.ff_name);
				cp = &buf[strlen(buf) - 3];
				strcpy (cp, "txt");
				if (access (buf, 0) != NULL)	{
					sprintf(buf,"%s/spool/mail/control/%s", dirname, ff.ff_name);
					(void) remove (buf);
				}
			} while (findnext(&ff) == 0);
		}

	}
#endif	/* MSDOS */
}

