#include "global.h"
#ifdef STATS_AREA
#include "stats.h"


struct area_data	{

	char 	*name;			/* area name - from areas & areas.sys files */
	struct area_data *next;		/* next in linked list */

	/* there are two 2 element arrays used:
	   xxx[0] is msgs listed, xxx[1] is msgs read
	   xxx2[0] is msgs received, xxx2[1] is number of area changes */
	long	usage[2];		/* total cumulative usage */
	long	usage2[2];		/* total cumulative usage */

	/* these are for daily and weekly stats - 2 element arrays, as before */
	long	hourly[24][2];		/* hourly usage */
	long	hourly2[24][2];		/* hourly usage */
	long	daily[7][2];		/* daily usage */
	long	daily2[7][2];		/* daily usage */
	long	monthly[31][2];		/* day/month usage */
	long	monthly2[31][2];	/* day/month usage */
	long	yearly[12][2];		/* month/year usage */
	long	yearly2[12][2];		/* month/year usage */

	/* these are the current hour and day - not updated till period is complete */
	long	hour[2];		/* current hour's usage */
	long	hour2[2];		/* current hour's usage */
	long	day[2];			/* current day's usage */
	long	day2[2];		/* current day's usage */
	long	month[2];		/* current year's usage */
	long	month2[2];		/* current year's usage */
};


static struct area_stats	{
	long	days;			/* days that stats are valid for */

	/* the individual BBS's data records are stored in a linked list */
	struct area_data *head;

	/* last stats start time */
	time_t	start;

	/* last update time */
	time_t	last;
} areastats;


static struct area_data *sanity_check __ARGS((int argc,char *argv[],void *p));
static struct area_data *find_entry __ARGS((char *name));
static struct area_data *create_entry __ARGS((char *name));


static const char DFAR areadailyhdr[] = "%7.7s%-36.36sMSG READ\n\n";
static const char DFAR areadailyhdr2[] = "%8.8s%-35.35sAREA CHG\n\n";
static const char DFAR areaweeklyhdr[] = "%12.12s%-40.40sMSG READ\n\n";
static const char DFAR areaweeklyhdr2[] = "%12.12s%-40.40sAREA CHG\n\n";
static const char DFAR listedstr[] = "MSG LISTED";
static const char DFAR receivedstr[] = "MSG RECV";
static const char DFAR inareastr[] = "%s usage";
static const char DFAR areamonthlyhdr[] = "%10.10s%-44.44sMSG READ\n\n";
static const char DFAR areamonthlyhdr2[] = "%12.12s%-42.42sAREA CHG\n\n";
static const char DFAR areayearlyhdr[] = "%1.1s%-24.24sMSG READ\n\n";
static const char DFAR areayearlyhdr2[] = "%2.2s%-23.23sAREA CHG\n\n";


static struct cmds DFAR STATSareacmds[] = {
	{ "clear",	doSTATclear_area,	0,	0,	NULLCHAR },
	{ "daily",	STATdaily_area,		0,	0,	NULLCHAR },
	{ "general",	STATgeneral_area,	0, 	0,	NULLCHAR },
	{ "list",	STATlist_area,		0, 	0,	NULLCHAR },
	{ "monthly",	STATmonthly_area,	0, 	0,	NULLCHAR },
	{ "weekly",	STATweekly_area,	0, 	0,	NULLCHAR },
	{ "yearly",	STATyearly_area,	0, 	0,	NULLCHAR },
	{ NULLCHAR,	NULL,			0,	0,	NULLCHAR }
};



int
doSTATarea(argc,argv,p)
int argc;
char *argv[];
void *p;
{
char *temp;

	if (argc == 3)	{
		temp = argv[1];
		argv[1] = argv[2];
		argv[2] = temp;
	} else if (argc == 2 && tolower(argv[1][0]) != 'l' )
		tprintf ("Syntax: stats area <areaname> <subcommand>\n\n");
	return subcmd(STATSareacmds,argc,argv,p);
}


static struct area_data *
find_entry (name)
char *name;
{
struct area_data *fd;

	fd = areastats.head;
	while (fd)	{
		if (!stricmp (name, fd->name))
			return (fd);
		fd = fd->next;
	}
	return ((struct area_data *)-1);
}


static struct area_data *
create_entry (name)
char *name;
{
struct area_data *fd;

	fd = find_entry (name);
	if (fd == (struct area_data *)-1)	{
		fd = callocw (1, sizeof (struct area_data)); /* no error checking, yet */
		fd->name = strdup (name);
		strupr (fd->name);
		fd->next = areastats.head;
		areastats.head = fd;
	}
	return (fd);
}


static struct area_data *
sanity_check(argc,argv,p)
int argc;
char *argv[];
void *p;
{
struct area_data *fd;

	if (argc < 2)	{
		tprintf ("This command requires an additional 'areaname' parameter\n");
		return ((struct area_data *)-1);
	}
	
	fd = find_entry(argv[1]);
	if (fd == (struct area_data *)-1)
		tprintf ("Statistics data for that area not found\n");
	return (fd);
}


int
doSTATclear_area(argc,argv,p)
int argc;
char *argv[];
void *p;
{
struct area_data *fd, *temp;

	if(Curproc->input != Command->input)
		tputs (STAT_cannotclear);
	else	{
		fd = areastats.head;
		while (fd)	{
			free (fd->name);
			temp = fd;
			fd = fd->next;
			free (temp);
		}

		memset (&areastats, 0, sizeof (struct area_stats));
		areastats.days = 1;
		areastats.start = time((time_t *)0);
		savestats_area();
		log (-1, "Clearing area stats");
	}
	return 0;
}


int
STATlist_area(argc,argv,p)
int argc;
char *argv[];
void *p;
{
struct area_data *fd;
int theindex = 0;

	tputs ("Areas with defined statistics:\n\n");
	fd = areastats.head;
	while (fd)	{
		tprintf ("%-19.19s", fd->name);
		if (!(++theindex % 4))
			tputc ('\n');
		fd = fd->next;
	}
	tputc ('\n');
	if (theindex % 4)
		tputc ('\n');
	return 0;
}


int
STATgeneral_area(argc,argv,p)
int argc;
char *argv[];
void *p;
{
char buf1[45], buf2[26], buf3[36];
struct area_data *fd;

	if ((fd = sanity_check (argc, argv, p)) == (struct area_data *)-1)
		return 0;

	tprintf ("\n%26.26s: %-26.26s%-24.24s\n", fd->name, listedstr, "MSG READ");
	sprintf (buf1, "%ld", fd->usage[0]);
	sprintf (buf2, "%ld", fd->usage[1]);
	sprintf (buf3, "Usage since %6.6s", &(ctime(&areastats.start))[4]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", buf3, buf1, buf2);
	sprintf (buf1, "%ld", fd->day[0]);
	sprintf (buf2, "%ld", fd->day[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", "Usage since midnight",
		buf1, buf2);
	sprintf (buf1, "%ld", fd->hour[0]);
	sprintf (buf2, "%ld", fd->hour[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", "Usage this hour",
		buf1, buf2);
	sprintf (buf1, "%d", (areastats.days) ? (int)(fd->usage[0] / areastats.days) : (int)fd->usage[0]);
	sprintf (buf2, "%d", (areastats.days) ? (int)(fd->usage[1] / areastats.days) : (int)fd->usage[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", "Average usage per day",
		buf1, buf2);

	tprintf ("\n%26.26s: %-26.26s%-24.24s\n", fd->name, receivedstr, "AREA CHG");
	sprintf (buf1, "%ld", fd->usage2[0]);
	sprintf (buf2, "%ld", fd->usage2[1]);
	sprintf (buf3, "Usage since %6.6s", &(ctime(&areastats.start))[4]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", buf3, buf1, buf2);
	sprintf (buf1, "%ld", fd->day2[0]);
	sprintf (buf2, "%ld", fd->day2[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", "Usage since midnight",
		buf1, buf2);
	sprintf (buf1, "%ld", fd->hour2[0]);
	sprintf (buf2, "%ld", fd->hour2[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", "Usage this hour",
		buf1, buf2);
	sprintf (buf1, "%d", (areastats.days) ? (int)(fd->usage2[0] / areastats.days) : (int)fd->usage2[0]);
	sprintf (buf2, "%d", (areastats.days) ? (int)(fd->usage2[1] / areastats.days) : (int)fd->usage2[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n\n", "Average usage per day",
		buf1, buf2);

	return 0;
}



int
STATdaily_area(argc,argv,p)
int argc;
char *argv[];
void *p;
{
char buf[45];
struct area_data *fd;

	if ((fd = sanity_check (argc, argv, p)) == (struct area_data *)-1)
		return 0;
	sprintf (buf, inareastr, fd->name);
	tprintf (dailyhdr, buf);
	tprintf (areadailyhdr, STAT_emptystr,listedstr);
	doGraph (24, fd->hourly);
	tputs (STAT_dailytrailer);
	tprintf (areadailyhdr2, STAT_emptystr,receivedstr);
	doGraph (24, fd->hourly2);
	tputs (STAT_dailytrailer);
	return 0;
}


int
STATweekly_area(argc,argv,p)
int argc;
char *argv[];
void *p;
{
char buf[45];
struct area_data *fd;

	if ((fd = sanity_check (argc, argv, p)) == (struct area_data *)-1)
		return 0;
	sprintf (buf, inareastr, fd->name);
	tprintf (weeklyhdr, buf);
	tprintf (areaweeklyhdr, STAT_emptystr,listedstr);
	doGraph (7, fd->daily);
	tputs (STAT_weeklytrailer);
	tprintf (areaweeklyhdr2, STAT_emptystr,receivedstr);
	doGraph (7, fd->daily2);
	tputs (STAT_weeklytrailer);
	return 0;
}


int
STATmonthly_area(argc,argv,p)
int argc;
char *argv[];
void *p;
{
char buf[45];
struct area_data *fd;

	if ((fd = sanity_check (argc, argv, p)) == (struct area_data *)-1)
		return 0;
	sprintf (buf, inareastr, fd->name);
	tprintf (monthlyhdr, buf);
	tprintf (areamonthlyhdr, STAT_emptystr,listedstr);
	doGraph (31, fd->monthly);
	tputs (STAT_monthlytrailer);
	tprintf (areamonthlyhdr2, STAT_emptystr,receivedstr);
	doGraph (31, fd->monthly2);
	tputs (STAT_monthlytrailer);
	return 0;
}


int
STATyearly_area(argc,argv,p)
int argc;
char *argv[];
void *p;
{
char buf[45];
struct area_data *fd;

	if ((fd = sanity_check (argc, argv, p)) == (struct area_data *)-1)
		return 0;
	sprintf (buf, inareastr, fd->name);
	tprintf (yearlyhdr, buf);
	tprintf (areayearlyhdr, STAT_emptystr,listedstr);
	doGraph (12, fd->yearly);
	tputs (STAT_yearlytrailer);
	tprintf (areayearlyhdr2, STAT_emptystr,receivedstr);
	doGraph (12, fd->yearly2);
	tputs (STAT_yearlytrailer);
	return 0;
}


void
STATS_addarea (int which, int amount, char *name)
{
struct area_data *fd;

	if (which < 0 || which > 3)
		return;
	if (issysarea(name))	{
		fd = create_entry (name);
		if (which < 2)	{
			which %= 2;
			fd->usage[which] += amount;
			fd->hour[which] += amount;
			fd->day[which] += amount;
			fd->month[which] += amount;
		} else {
			which %= 2;
			fd->usage2[which] += amount;
			fd->hour2[which] += amount;
			fd->day2[which] += amount;
			fd->month2[which] += amount;
		}
	}
}


void
updatestats_area (void)
{
	/* nothing, at this time - addareastats() does all the work */
}


void
loadstats_area(void)
{
struct area_data *fd;
char buffer[256], *cp;
const char *name = "area";
long *lp;
FILE *fp;

	sprintf (buffer, "%s/%s", STATSDir, name);
	fp = fopen (buffer, "r");
	if (fp != NULLFILE)	{
		pwait (NULL);
		fgets (buffer, 79, fp);
		if (feof(fp))
			goto done;
		rip (buffer);
		cp = strchr (buffer, ' ');
		if (!cp)	{
			log (-1, "Error in loading stats file '%s/%s'", STATSDir, name);
			goto done;
		}
		areastats.days = atol (++cp);
		while (!feof(fp))	{
			pwait (NULL);
			fgets (buffer, 79, fp);
			if (feof(fp))
				continue;
			rip (buffer);
			if (strnicmp (buffer, "Name:", 5))
				break;
			fd = create_entry (&buffer[6]);
			lp = (long *)&fd->usage;
			while (!feof(fp))	{
				pwait (NULL);
				fgets (buffer, 79, fp);
				if (feof(fp))
					continue;
				rip (buffer);
				cp = strchr (buffer, ' ');
				if (!cp)	{
					log (-1, "Error in loading stats file '%s/%s'", STATSDir, name);
					goto done;
				}
				*lp++ = atol (++cp);
				if (lp > (long *)&fd->month2[1])
					break;
			}
		}
		if (!feof(fp))	{
			cp = strchr (buffer, ' ');
			if (!cp)	{
				log (-1, "Error in loading stats file '%s/%s'", STATSDir, name);
				goto done;
			}
			areastats.start = atol (++cp);

			pwait (NULL);
			fgets (buffer, 79, fp);
			if (feof(fp))
				goto done;
			rip (buffer);
			cp = strchr (buffer, ' ');
			if (!cp)	{
				log (-1, "Error in loading stats file '%s/%s'", STATSDir, name);
				goto done;
			}
			areastats.last = atol (++cp);
		}
done:		fclose (fp);
	} else
		log (-1, "Can't open stats file '%s/%s'", STATSDir, name);
	pwait (NULL);
}


void
savestats_area(void)
{
FILE *fp;
int k;
char buffer[256];
struct area_data *fd;

	sprintf (buffer, "%s/area", STATSDir);
	fp = fopen (buffer, "w");
	if (fp != NULLFILE)	{
		fprintf (fp, "Days: %ld\n", areastats.days);
		fd = areastats.head;
		while (fd)	{
#if 0
			if (!issysarea(fd->name))	{
				fd = fd->next;
				continue;
			}
#endif
			pwait (NULL);
			fprintf (fp, "Name: %s\n", fd->name);
			fprintf (fp, "Usage[0]: %ld\nUsage[1]: %ld\n", fd->usage[0], fd->usage[1]);
			fprintf (fp, "Usage2[0]: %ld\nUsage2[1]: %ld\n", fd->usage2[0], fd->usage2[1]);
			for (k = 0; k < 24; k++)
				fprintf (fp, "Hourly[%d][0]: %ld\nHourly[%d][1]: %ld\n",
					k, fd->hourly[k][0], k, fd->hourly[k][1]);
			for (k = 0; k < 24; k++)
				fprintf (fp, "Hourly2[%d][0]: %ld\nHourly2[%d][1]: %ld\n",
					k, fd->hourly2[k][0], k, fd->hourly2[k][1]);
			for (k = 0; k < 7; k++)
				fprintf (fp, "Daily[%d][0]: %ld\nDaily[%d][1]: %ld\n",
					k, fd->daily[k][0], k, fd->daily[k][1]);
			for (k = 0; k < 7; k++)
				fprintf (fp, "Daily2[%d][0]: %ld\nDaily2[%d][1]: %ld\n",
					k, fd->daily2[k][0], k, fd->daily2[k][1]);
			for (k = 0; k < 31; k++)
				fprintf (fp, "Monthly[%d][0]: %ld\nMonthly[%d][1]: %ld\n",
					k, fd->monthly[k][0], k, fd->monthly[k][1]);
			for (k = 0; k < 31; k++)
				fprintf (fp, "Monthly2[%d][0]: %ld\nMonthly2[%d][1]: %ld\n",
					k, fd->monthly2[k][0], k, fd->monthly2[k][1]);
			for (k = 0; k < 12; k++)
				fprintf (fp, "Yearly[%d][0]: %ld\nYearly[%d][1]: %ld\n",
					k, fd->yearly[k][0], k, fd->yearly[k][1]);
			for (k = 0; k < 12; k++)
				fprintf (fp, "Yearly2[%d][0]: %ld\nYearly2[%d][1]: %ld\n",
					k, fd->yearly2[k][0], k, fd->yearly2[k][1]);
			fprintf (fp, "Hour[0]: %ld\nHour[1]: %ld\n", fd->hour[0], fd->hour[1]);
			fprintf (fp, "Hour2[0]: %ld\nHour2[1]: %ld\n", fd->hour2[0], fd->hour2[1]);
			fprintf (fp, "Day[0]: %ld\nDay[1]: %ld\n", fd->day[0], fd->day[1]);
			fprintf (fp, "Day2[0]: %ld\nDay2[1]: %ld\n", fd->day2[0], fd->day2[1]);
			fprintf (fp, "Month[0]: %ld\nMonth[1]: %ld\n", fd->month[0], fd->month[1]);
			fprintf (fp, "Month2[0]: %ld\nMonth2[1]: %ld\n", fd->month2[0], fd->month2[1]);
			fd = fd->next;
		}
		fprintf (fp, "Start: %ld\n", areastats.start);
		fprintf (fp, "Last: %ld\n", areastats.last);
		fclose (fp);
	} else
		log (-1, "Can't open stats file '%s/area'", STATSDir);
	pwait (NULL);
}


void
newhour_area (int hour)
{
struct area_data *fd;

	fd = areastats.head;
	while (fd)	{
		fd->hourly[hour][0] = fd->hour[0];
		fd->hourly[hour][1] = fd->hour[1];
		fd->hour[0] = fd->hour[1] = 0;
		fd->hourly2[hour][0] = fd->hour2[0];
		fd->hourly2[hour][1] = fd->hour2[1];
		fd->hour2[0] = fd->hour2[1] = 0;
		fd = fd->next;
	}
}


void
newday_area (int day)
{
struct area_data *fd;

	fd = areastats.head;
	while (fd)	{
		fd->daily[day][0] = fd->day[0];
		fd->daily[day][1] = fd->day[1];
		fd->daily2[day][0] = fd->day2[0];
		fd->daily2[day][1] = fd->day2[1];
		fd = fd->next;
	}
}


void
endmonthclear_area (int day, int month)
{
int k;
struct area_data *fd;
FILE *fp;

	fd = areastats.head;
	fp = tmpfile();
	fprintf (fp, "Monthly Area Stats for the month of %s: %s\n\n", Months[month], Hostname);
	while (fd)	{
		/* clear out non-existent days of last month */
		for (k = day; k < 31; k++)	{
			fd->monthly[k][0] = fd->monthly[k][1] = 0L;
			fd->monthly2[k][0] = fd->monthly2[k][1] = 0L;
		}
		fd->yearly[month][0] = fd->month[0];
		fd->yearly[month][1] = fd->month[1];
		fprintf (fp, "[%s] Messages Listed: %ld\n[%s] Messages Read: %ld\n", fd->name, fd->month[0], fd->name, fd->month[1]);
		fprintf (fp, "[%s] Messages Received: %ld\n[%s] Area Changes: %ld\n", fd->name, fd->month2[0], fd->name, fd->month2[1]);
		fd->month[0] = fd->month[1] = 0;
		fd->month2[0] = fd->month2[1] = 0;
		fd = fd->next;
	}
	rewind (fp);
	rdaemon (fp, NULLCHAR, NULLCHAR, "sysop", "Monthly Area Stats", 'P', 0);
	fclose (fp);
}


void
endday_area (int day)
{
struct area_data *fd;

	fd = areastats.head;
	while (fd)	{
		fd->monthly[day][0] = fd->day[0];
		fd->monthly[day][1] = fd->day[1];
		fd->day[0] = fd->day[1] = 0;
		fd->monthly2[day][0] = fd->day2[0];
		fd->monthly2[day][1] = fd->day2[1];
		fd->day2[0] = fd->day2[1] = 0;
		fd = fd->next;
	}
	areastats.days++;
}


void
eachcycle_area (time_t now)
{
	areastats.last = now;
}


void
init_area (time_t now)
{
	areastats.days = 1;
	areastats.start = now;
}


#endif /* STATS_AREA */
