#ifdef MSDOS
#include <conio.h>
#include <dir.h>
#include <dos.h>
#include <io.h>
#endif
#include "global.h"
#include "commands.h"
#include "session.h"
#include "timer.h"

#if !defined(_lint) && !defined(MSDOS)
static char rcsid[] OPTIONAL = "$Id: ssaver.c,v 1.9 1996/07/15 04:47:11 root Exp root $";
#endif

#ifdef SCREENSAVER
extern unsigned char SCREENwidth, SCREENlength;
int32 LastIO, ScreenSaver;
static int ss_line, state, delayit, statline;

int dossaver __ARGS((int argc,char *argv[],void *p));
extern void statLineToggle __ARGS((void));
void setscreens __ARGS((int back, int fore, int clr));

#if defined(TNOS_68K) || defined(UNIX)
#undef tputs
#include <ncurses.h>
static WINDOW *saved;
extern short UseCurses;
#ifdef TNOS_68K
extern chtype MY_NORMAL;
#endif
#endif

#ifdef UNIX
extern int16 intrace;
#endif


#define DELAYVAL 2

void
screensaver ()
{
	if (!ScreenSaver)
		return;
#ifdef TNOS_68K
	if (!UseCurses)
		return;
#endif
	if (secclock() > (LastIO + ScreenSaver))	{
		if (!state)	{
			statline = Current->screen->statline;
			if (statline)
				statLineToggle ();
			state = 1;
/* next line is a problem for linux version */
			swapscreen (Current, NULLSESSION);
#if defined(TNOS_68K) || defined(UNIX)
			saved = newwin (24, 80, 0, 0);
#ifdef TNOS_68K
			wattrset (saved, MY_NORMAL);
#endif
			leaveok (saved, 1);
#else
			_setcursortype (_NOCURSOR);
#endif
			ss_line = delayit = 0;
		}
		if (!delayit++)	{
#if !defined(TNOS_68K) || !defined(UNIX)
			setscreens (0, 7, 1);
			gotoxy (12, ++ss_line);
			ss_line %= SCREENlength;
			printf (" TNOS Screen Saver Active... Press any key to continue ");
			fflush (stdout);
#else
			werase (saved);
			wmove (saved, ss_line++, 12);
			ss_line %= SCREENlength;
			waddstr (saved, " TNOS Screen Saver Active... Press any key to continue ");
			wrefresh (saved);
#endif
		}
		delayit %= DELAYVAL;
	} else if (state)	{
#if defined(TNOS_68K) || defined(UNIX)
		delwin (saved);
#endif
		swapscreen (NULLSESSION, Current);
		state = 0;
#if !defined(TNOS_68K) || !defined(UNIX)
		_setcursortype (_NORMALCURSOR);
#endif
		if (statline)
			statLineToggle();
	}
}

/* set the screen saver value */
int dossaver(argc, argv, p)
int argc;
char *argv[];
void *p;
{
	LastIO = secclock();
	return setlong(&ScreenSaver,"Screen Saver delay (seconds)",argc,argv);

}

void
sskick()
{
#ifdef UNIX

	if (!intrace && ScreenSaver)	{
#else
	if (ScreenSaver)	{
#endif
		LastIO = secclock();
		if (state)
			screensaver();
	}
}

int
ssenabled ()
{
	return state;
}

#endif /* SCREENSAVER */

