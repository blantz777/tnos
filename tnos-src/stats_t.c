#include "global.h"
#ifdef STATS_TFC
#include "stats.h"



static struct tfc_stats	{
	long	days;			/* days that stats are valid for */

	/* there are two 2 element arrays used:
	   xxx[0] is bulletins, xxx[1] is personal
	   xxx2[0] is NTS, xxx2[1] is forwarded */
	long	messages[2];		/* total cumulative traffic */
	long	messages2[2];		/* total cumulative traffic */

	/* these are for daily and weekly stats - two 2 element arrays, as before */
	long	hourly[24][2];		/* hourly info */
	long	hourly2[24][2];		/* hourly info */
	long	daily[7][2];		/* daily info */
	long	daily2[7][2];		/* daily info */
	long	monthly[31][2];		/* day/month info */
	long	monthly2[31][2];	/* day/month info */
	long	yearly[12][2];		/* month/year info */
	long	yearly2[12][2];		/* month/year info */

	/* these are the current hour and day - not updated till period is complete */
	long	hour[2];		/* current hour's info */
	long	hour2[2];		/* current hour's info */
	long	day[2];			/* current day's info */
	long	day2[2];		/* current day's info */
	long	month[2];		/* current month's info */
	long	month2[2];		/* current month's info */

	/* last stats start time */
	time_t	start;

	/* last update time */
	time_t	last;
} tfcstats;


static const char DFAR tfcdailyhdr[] = "%8.8s%-35.35sPERSONAL\n\n";
static const char DFAR tfcdailyhdr2[] = "%10.10s%-32.32sFORWARDED\n\n";
static const char DFAR tfcweeklyhdr[] = "%12.12s%-41.41sPERSONAL\n\n";
static const char DFAR tfcweeklyhdr2[] = "%15.15s%-37.37sFORWARDED\n\n";
static const char DFAR usagestr[] = "Traffic";
static const char DFAR trafficstr[] = "TRAFFIC";
static const char DFAR bulletinstr[] = "BULLETINS";
static const char DFAR ntsstr[] = "NTS";
static const char DFAR tfcmonthlyhdr[] = "%11.11s%-43.43sPERSONAL\n\n";
static const char DFAR tfcmonthlyhdr2[] = "%14.14s%-39.39sFORWARDED\n\n";
static const char DFAR tfcyearlyhdr[] = "%2.2s%-23.23sPERSONAL\n\n";
static const char DFAR tfcyearlyhdr2[] = "%4.4s%-21.21sFORWARDED\n\n";


static struct cmds DFAR STATStrafficcmds[] = {
	{ "clear",	doSTATclear_tfc,0,	0,	NULLCHAR },
	{ "daily",	STATdaily_tfc,	0,	0,	NULLCHAR },
	{ "general",	STATgeneral_tfc,0, 	0,	NULLCHAR },
	{ "monthly",	STATmonthly_tfc,0, 	0,	NULLCHAR },
	{ "weekly",	STATweekly_tfc,	0, 	0,	NULLCHAR },
	{ "yearly",	STATyearly_tfc,	0, 	0,	NULLCHAR },
	{ NULLCHAR,	NULL,		0,	0,	NULLCHAR }
};



int
doSTATtraffic(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	return subcmd(STATStrafficcmds,argc,argv,p);
}


int
doSTATclear_tfc(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	if(Curproc->input != Command->input)
		tputs (STAT_cannotclear);
	else	{
		memset (&tfcstats, 0, sizeof (struct tfc_stats));
		tfcstats.days = 1;
		tfcstats.start = time((time_t *)0);
		savestats_tfc();
		log (-1, "Clearing traffic stats");
	}
	return 0;
}


int
STATgeneral_tfc(argc,argv,p)
int argc;
char *argv[];
void *p;
{
char buf1[26], buf2[26], buf3[36];

	tprintf ("\n%26.26s: %-26.26s%-24.24s\n", trafficstr, bulletinstr, "PERSONAL");
	sprintf (buf1, "%ld", tfcstats.messages[0]);
	sprintf (buf2, "%ld", tfcstats.messages[1]);
	sprintf (buf3, "Traffic since %6.6s", &(ctime(&tfcstats.start))[4]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", buf3, buf1, buf2);
	sprintf (buf1, "%ld", tfcstats.day[0]);
	sprintf (buf2, "%ld", tfcstats.day[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", "Traffic since midnight",
		buf1, buf2);
	sprintf (buf1, "%ld", tfcstats.hour[0]);
	sprintf (buf2, "%ld", tfcstats.hour[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", "Traffic this hour",
		buf1, buf2);
	sprintf (buf1, "%d", (tfcstats.days) ? (int)(tfcstats.messages[0] / tfcstats.days) : (int)tfcstats.messages[0]);
	sprintf (buf2, "%d", (tfcstats.days) ? (int)(tfcstats.messages[1] / tfcstats.days) : (int)tfcstats.messages[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n\n", "Average traffic per day",
		buf1, buf2);

	tprintf ("\n%26.26s: %-26.26s%-24.24s\n", trafficstr, ntsstr, "FORWARDED");
	sprintf (buf1, "%ld", tfcstats.messages2[0]);
	sprintf (buf2, "%ld", tfcstats.messages2[1]);
	sprintf (buf3, "Traffic since %6.6s", &(ctime(&tfcstats.start))[4]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", buf3, buf1, buf2);
	sprintf (buf1, "%ld", tfcstats.day2[0]);
	sprintf (buf2, "%ld", tfcstats.day2[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", "Traffic since midnight",
		buf1, buf2);
	sprintf (buf1, "%ld", tfcstats.hour2[0]);
	sprintf (buf2, "%ld", tfcstats.hour2[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n", "Traffic this hour",
		buf1, buf2);
	sprintf (buf1, "%d", (tfcstats.days) ? (int)(tfcstats.messages2[0] / tfcstats.days) : (int)tfcstats.messages2[0]);
	sprintf (buf2, "%d", (tfcstats.days) ? (int)(tfcstats.messages2[1] / tfcstats.days) : (int)tfcstats.messages2[1]);
	tprintf ("  %24.24s: %-26.26s%-24.24s\n\n", "Average traffic per day",
		buf1, buf2);

	return 0;
}


int
STATdaily_tfc(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	tprintf (dailyhdr, usagestr);
	tprintf (tfcdailyhdr, STAT_emptystr,bulletinstr);
	doGraph (24, tfcstats.hourly);
	tputs (STAT_dailytrailer);
	tprintf (tfcdailyhdr2, STAT_emptystr,ntsstr);
	doGraph (24, tfcstats.hourly2);
	tputs (STAT_dailytrailer);
	return 0;
}


int
STATweekly_tfc(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	tprintf (weeklyhdr, usagestr);
	tprintf (tfcweeklyhdr, STAT_emptystr,bulletinstr);
	doGraph (7, tfcstats.daily);
	tputs (STAT_weeklytrailer);
	tprintf (tfcweeklyhdr2, STAT_emptystr,ntsstr);
	doGraph (7, tfcstats.daily2);
	tputs (STAT_weeklytrailer);
	return 0;
}


int
STATmonthly_tfc(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	tprintf (monthlyhdr, usagestr);
	tprintf (tfcmonthlyhdr, STAT_emptystr,bulletinstr);
	doGraph (31, tfcstats.monthly);
	tputs (STAT_monthlytrailer);
	tprintf (tfcmonthlyhdr2, STAT_emptystr,ntsstr);
	doGraph (31, tfcstats.monthly2);
	tputs (STAT_monthlytrailer);
	return 0;
}


int
STATyearly_tfc(argc,argv,p)
int argc;
char *argv[];
void *p;
{
	tprintf (yearlyhdr, usagestr);
	tprintf (tfcyearlyhdr, STAT_emptystr,bulletinstr);
	doGraph (12, tfcstats.yearly);
	tputs (STAT_yearlytrailer);
	tprintf (tfcyearlyhdr2, STAT_emptystr,ntsstr);
	doGraph (12, tfcstats.yearly2);
	tputs (STAT_yearlytrailer);
	return 0;
}


void
STATS_addtfc (int which, int amount)
{
	if (which < 0 || which > 3)
		return;
	if (which < 2)	{
		which %= 2;
		tfcstats.messages[which] += amount;
		tfcstats.hour[which] += amount;
		tfcstats.day[which] += amount;
		tfcstats.month[which] += amount;
	} else	{
		which %= 2;
		tfcstats.messages2[which] += amount;
		tfcstats.hour2[which] += amount;
		tfcstats.day2[which] += amount;
		tfcstats.month2[which] += amount;
	}
}


void
updatestats_tfc (void)
{
	/* nothing, at this time - addtfcstats() does all the work */
}


void
loadstats_tfc(void)
{
	loadstats ("traffic", &tfcstats, &tfcstats.last);
}


void
savestats_tfc(void)
{
FILE *fp;
int k;
char buffer[256];

	sprintf (buffer, "%s/traffic", STATSDir);
	fp = fopen (buffer, "w");
	if (fp != NULLFILE)	{
		pwait (NULL);
		fprintf (fp, "Days: %ld\nMessages[0]: %ld\nMessages[1]: %ld\n",
			tfcstats.days, tfcstats.messages[0], tfcstats.messages[1]);
		fprintf (fp, "Messages2[0]: %ld\nMessages2[1]: %ld\n",
			tfcstats.messages2[0], tfcstats.messages2[1]);
		for (k = 0; k < 24; k++)
			fprintf (fp, "Hourly[%d][0]: %ld\nHourly[%d][1]: %ld\n",
				k, tfcstats.hourly[k][0], k, tfcstats.hourly[k][1]);
		for (k = 0; k < 24; k++)
			fprintf (fp, "Hourly2[%d][0]: %ld\nHourly2[%d][1]: %ld\n",
				k, tfcstats.hourly2[k][0], k, tfcstats.hourly2[k][1]);
		for (k = 0; k < 7; k++)
			fprintf (fp, "Daily[%d][0]: %ld\nDaily[%d][1]: %ld\n",
				k, tfcstats.daily[k][0], k, tfcstats.daily[k][1]);
		for (k = 0; k < 7; k++)
			fprintf (fp, "Daily2[%d][0]: %ld\nDaily2[%d][1]: %ld\n",
				k, tfcstats.daily2[k][0], k, tfcstats.daily2[k][1]);
		for (k = 0; k < 31; k++)
			fprintf (fp, "Monthly[%d][0]: %ld\nMonthly[%d][1]: %ld\n",
				k, tfcstats.monthly[k][0], k, tfcstats.monthly[k][1]);
		for (k = 0; k < 31; k++)
			fprintf (fp, "Monthly2[%d][0]: %ld\nMonthly2[%d][1]: %ld\n",
				k, tfcstats.monthly2[k][0], k, tfcstats.monthly2[k][1]);
		for (k = 0; k < 12; k++)
			fprintf (fp, "Yearly[%d][0]: %ld\nYearly[%d][1]: %ld\n",
				k, tfcstats.yearly[k][0], k, tfcstats.yearly[k][1]);
		for (k = 0; k < 12; k++)
			fprintf (fp, "Yearly2[%d][0]: %ld\nYearly2[%d][1]: %ld\n",
				k, tfcstats.yearly2[k][0], k, tfcstats.yearly2[k][1]);
		fprintf (fp, "Hour[0]: %ld\nHour[1]: %ld\n",
			tfcstats.hour[0], tfcstats.hour[1]);
		fprintf (fp, "Hour2[0]: %ld\nHour2[1]: %ld\n",
			tfcstats.hour2[0], tfcstats.hour2[1]);
		fprintf (fp, "Day[0]: %ld\nDay[1]: %ld\n",
			tfcstats.day[0], tfcstats.day[1]);
		fprintf (fp, "Day2[0]: %ld\nDay2[1]: %ld\n",
			tfcstats.day2[0], tfcstats.day2[1]);
		fprintf (fp, "Month[0]: %ld\nMonth[1]: %ld\n",
			tfcstats.month[0], tfcstats.month[1]);
		fprintf (fp, "Month2[0]: %ld\nMonth2[1]: %ld\n",
			tfcstats.month2[0], tfcstats.month2[1]);
		fprintf (fp, "Start: %ld\n", tfcstats.start);
		fprintf (fp, "Last: %ld\n", tfcstats.last);
		fclose (fp);
	} else
		log (-1, "Can't open stats file '%s/traffic'", STATSDir);
	pwait (NULL);
}


void
newhour_tfc (int hour)
{
	tfcstats.hourly[hour][0] = tfcstats.hour[0];
	tfcstats.hourly[hour][1] = tfcstats.hour[1];
	tfcstats.hour[0] = tfcstats.hour[1] = 0;
	tfcstats.hourly2[hour][0] = tfcstats.hour2[0];
	tfcstats.hourly2[hour][1] = tfcstats.hour2[1];
	tfcstats.hour2[0] = tfcstats.hour2[1] = 0;
}


void
newday_tfc (int day)
{
	tfcstats.daily[day][0] = tfcstats.day[0];
	tfcstats.daily[day][1] = tfcstats.day[1];
	tfcstats.daily2[day][0] = tfcstats.day2[0];
	tfcstats.daily2[day][1] = tfcstats.day2[1];
}


void
endmonthclear_tfc (int day, int month)
{
int k;
FILE *fp;

	/* clear out non-existent days of last month */
	for (k = day; k < 31; k++)	{
		tfcstats.monthly[k][0] = tfcstats.monthly[k][1] = 0L;
		tfcstats.monthly2[k][0] = tfcstats.monthly2[k][1] = 0L;
	}
	tfcstats.yearly[month][0] = tfcstats.month[0];
	tfcstats.yearly[month][1] = tfcstats.month[1];
	tfcstats.yearly2[month][0] = tfcstats.month2[0];
	tfcstats.yearly2[month][1] = tfcstats.month2[1];
	fp = tmpfile();
	fprintf (fp, "Monthly Traffic Stats for the month of %s: %s\n\n", Months[month], Hostname);
	fprintf (fp, "Bulletins: %ld\nPersonal: %ld\nNTS: %ld\nForwarded: %ld\n",
		tfcstats.month[0], tfcstats.month[1], tfcstats.month2[0], tfcstats.month2[1]);
	rewind (fp);
	rdaemon (fp, NULLCHAR, NULLCHAR, "sysop", "Monthly Traffic Stats", 'P', 0);
	fclose (fp);
	tfcstats.month[0] = tfcstats.month[1] = 0;
	tfcstats.month2[0] = tfcstats.month2[1] = 0;
}


void
endday_tfc (int day)
{
	tfcstats.monthly[day][0] = tfcstats.day[0];
	tfcstats.monthly[day][1] = tfcstats.day[1];
	tfcstats.day[0] = tfcstats.day[1] = 0;
	tfcstats.monthly2[day][0] = tfcstats.day2[0];
	tfcstats.monthly2[day][1] = tfcstats.day2[1];
	tfcstats.day2[0] = tfcstats.day2[1] = 0;
	tfcstats.days++;
}


void
eachcycle_tfc (time_t now)
{
	tfcstats.last = now;
}


void
init_tfc (time_t now)
{
	tfcstats.days = 1;
	tfcstats.start = now;
}


#endif /* STATS_TFC */
