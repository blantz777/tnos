#
# Makefile for Tampa Network Operating System (TNOS)
#

VERSION = 1
RELEASE = 1
LEVEL = 3

# This defines whether this is a beta-test version or not. Make it blank
# for release level compiles
BETA = # -DBETA

# This is either 'a' for alpha, 'b' for beta, 'pl' for a interim patch
# level, or blank for release level compiles
SUBTYPE = # b

# This should be blank for release level compiles
SUBLEVEL = # 3

VERS = $(BETA) -DVERSION=\"$(VERSION).$(RELEASE)$(LEVEL)$(SUBTYPE)$(SUBLEVEL)\"


# Executable command names
CC = gcc
RM = rm -f
AR = ar rcv
MKDIR = mkdir

#
# Known patches are:
#
# -DNO_STRTOUL		System has no strtoul()
# -DNO_GETTOD		System uses ftime() instead of gettimeofday()
# -DNO_STRCASECMP	We must supply strcasecmp()
# -DNO_STRNCASECMP	No strncasecmp() (may not be tied to NO_STRCASECMP)
# -DIS_LITTLE_ENDIAN	Intel byte ordering, vs. Motorola
# -DNCURSES_182_BUG	Work around ncurses 1.8.2 bug (doesn't fully work)
# -DUSE_SETSTACK	Use the WAMPES setstack() tasking method
#
# SCO needs NO_STRTOUL, NO_GETTOD, NO_STRCASECMP, NO_STRNCASECMP, IS_LITTLE_ENDIAN
# Linux needs IS_LITTLE_ENDIAN
# Be aware that the non-IS_LITTLE_ENDIAN code has not yet been tested; and there
# are *no* definitions for thread switching on such systems.
#
PATCHES = -DIS_LITTLE_ENDIAN -DNCURSES_182_BUG # -DUSE_SETSTACK
#PATCHES = -DIS_LITTLE_ENDIAN

# Comment this out if you aren't using USE_SETSTACK
SETSTACK= # setsp.o

#
# Your curses library.  Linux wants ncurses; System V wants curses; BSD wants
# curses, termcap, and major work to substitute for missing features in BSD
# curses.  (Or install ncurses.)
#
# Slackware 1.1.0 and later use the convention of the ncurses headers with the
# traditional names in /usr/include/ncurses; sources compiled for BSD curses
# compile as is, for ncurses sources use -I/usr/include/ncurses and the source
# need not be changed.  This is a Good Thing.  (If you're not using ncurses,
# you don't need the ICURSES line.)  If your ncurses isn't installed that way,
# you may want to edit curses.c to use ncurses.h instead of curses.h and use
# -I/usr/local/include and -L/usr/local/lib here, or whatever you used to
# install ncurses.
#
ICURSES = -I/usr/include/ncurses
LCURSES = -lncurses

#
# Warnings --- disable for less noise, enable for more certainty :-)  gcc will
# whine about things like partly bracketed initializers if you specify -W, but
# this can be ignored unless you're trying to port JNOS to VMS....
#
# TNOS/Linux is much cleaner in this area, but there are some portability
# warnings still (-Wtraditional) and some non-globally-prototyped functions.
#
WARNINGS = -W -Wall -Wpointer-arith -Wcast-qual -Wcast-align \
	   -Waggregate-return -Wuninitialized -Wtraditional -Wconversion \
	   -Wstrict-prototypes -Wmissing-prototypes -Wnested-externs \
	   -Wcomment -Wenum-clash -Winline -Wid-clash-31 \
	   -Wwrite-strings $(TOUGHWARNINGS)


TOUGHWARNINGS = -Wshadow
#	   -Wredundant-decls \
#	   -Werror


# This is for use in testing.  Don't worry about it unless you want to be
# able to build custom versions.
NOS = tnos

# This defines the root directory that you want TNOS installed into.
NOSDIR = /nos

# I strongly advise leaving the debugging information in, because this is NOT
# production-quality code.  -g1 instead of -g3 will make nos smaller, however,
# and leaving off -g entirely will make it a LOT smaller.
DEBUG =  # -g3
DBGLIB = # -lg # -lefence

CFLAGS = -DUNIX -O2 $(DEBUG) $(PATCHES) $(WARNINGS) $(ICURSES) $(VERS)
CDEPFLAGS = -DUNIX $(PATCHES) $(ICURSES)

all:    hardware.h ctlcheck buildctl deldep basics # u2j

doeverything: initial most

most: realclean dep all install

basics: mkvers $(NOS)

mkvers: mkvers.c version.c config.h
	$(CC) $(CFLAGS) mkvers.c -o mkvers

buildctl: buildctl.o
	$(CC) $(CFLAGS) buildctl.c -o buildctl $(DBGLIB)

ctlcheck: ctlcheck.o
	$(CC) $(CFLAGS) ctlcheck.c -o ctlcheck $(DBGLIB)

deldep: deldep.o
	$(CC) $(CFLAGS) deldep.c -o deldep $(DBGLIB)

hardware.h: unix.h
	cp unix.h hardware.h

REQUIRED= main.o config.o version.o session.o tnos.o $(SETSTACK)


LIBS=	clients.a servers.a bootp.a internet.a ax25.a netrom.a \
	ppp.a net.a dump.a gps.a misc.a unix.a

CLIENTS= telnet.o ftpcli.o finger.o smtpcli.o hop.o \
        tip.o nntpcli.o popcli.o dialer.o rlogin.o callcli.o \
        mailcli.o pop2cli.o pop3cli.o rdate.o look.o

SERVERS= ttylink.o ftpserv.o smisc.o smtpserv.o convers.o \
        nntpserv.o fingerd.o mboxcmd.o mailbox.o mailbox2.o mailfor.o \
        bmutil.o popserv.o forward.o tipmail.o mailutil.o \
        expire.o calldbd.o buckbook.o pop2serv.o pop3serv.o \
	tutor.o reqsvr.o sam.o samlib.o delegate.o security.o mbfilter.o

BOOTP=	bootp.o bootpd.o bootpcmd.o bootpdip.o

INTERNET= tcpcmd.o tcpuser.o tcptimer.o tcpout.o tcpin.o \
	tcpsubr.o tcphdr.o tcpgate.o udpcmd.o udp.o udphdr.o \
	domain.o domhdr.o ripcmd.o rip.o \
	ipcmd.o ip.o iproute.o iphdr.o \
	icmpcmd.o icmp.o icmpmsg.o icmphdr.o \
	arpcmd.o arp.o arphdr.o rarp.o \
	netuser.o rspf.o rspfcmd.o rspfhdr.o bldsaddr.o

AX25=   ax25cmd.o ax25user.o ax25.o axheard.o ax25aar.o \
	lapbtime.o lapb.o kiss.o ax25subr.o ax25hdr.o ax25mail.o axui.o

NETROM=	nrcmd.o nr4user.o nr4timer.o nr4.o nr4subr.o nr4hdr.o \
	nr3.o nrs.o nrhdr.o nr4mail.o

PPP=	asy.o ppp.o pppcmd.o pppfsm.o ppplcp.o \
	ppppap.o pppipcp.o pppdump.o \
	slhc.o slhcdump.o slip.o

NET=	ftpsubr.o sockcmd.o sockuser.o socket.o sockutil.o  \
	iface.o timer.o ttydriv.o cmdparse.o \
	mbuf.o misc.o pathname.o audit.o files.o  \
	kernel.o ksubr.o getopt.o wildmat.o lzw.o \
	getline.o devparam.o md5.o view.o pool.o

DUMP= 	trace.o rspfdump.o \
	kissdump.o ax25dump.o arpdump.o nrdump.o rwhodump.o \
	ipdump.o icmpdump.o udpdump.o tcpdump.o ripdump.o

GPS=	position.o gps.o

MISC=	at.o xmodem.o help.o ssaver.o merge.o sort.o \
	search.o color.o translat.o

UNIX=	unix.o unixasy.o dirutil.o lcsum.o curses.o glob.o \
	sessmgr.o dumbcons.o rawcons.o

$(NOS): $(REQUIRED) $(LIBS)
	-ranlib $(LIBS)
	$(CC) $(CFLAGS) -o $(NOS) $(REQUIRED) $(LIBS) $(LCURSES) $(DBGLIB)
	-./mkvers $(NOSDIR)
	-@echo $(VERSION).$(RELEASE)$(LEVEL)$(SUBTYPE)$(SUBLEVEL) >current-development

clean:
	$(RM) *.[oa]

realclean: clean
	$(RM) hardware.h .depend

clients.a: $(CLIENTS)
	$(RM) clients.a
	$(AR) clients.a $(CLIENTS)

servers.a: $(SERVERS)
	$(RM) servers.a
	$(AR) servers.a $(SERVERS)

ppp.a: $(PPP)
	$(RM) ppp.a
	$(AR) ppp.a $(PPP)

bootp.a: $(BOOTP)
	$(RM) bootp.a
	$(AR) bootp.a $(BOOTP)

internet.a: $(INTERNET)
	$(RM) internet.a
	$(AR) internet.a $(INTERNET)

ax25.a: $(AX25)
	$(RM) ax25.a
	$(AR) ax25.a $(AX25)

netrom.a: $(NETROM)
	$(RM) netrom.a
	$(AR) netrom.a $(NETROM)

net.a: $(NET)
	$(RM) net.a
	$(AR) net.a $(NET)

dump.a: $(DUMP)
	$(RM) dump.a
	$(AR) dump.a $(DUMP)

misc.a: $(MISC)
	$(RM) misc.a
	$(AR) misc.a $(MISC)

gps.a:	$(GPS)
	$(RM) gps.a
	$(AR) gps.a $(GPS)

unix.a: $(UNIX)
	$(RM) unix.a
	$(AR) unix.a $(UNIX)

setsp.o: setsp.c
	$(CC) -E $< >setsp.s; cc -c setsp.s
 

depend dep: hardware.h
	$(CC) -MM $(CDEPFLAGS) *.c >.depend

initial:
	-$(MKDIR) --mode=777 $(NOSDIR)
	$(MKDIR) --mode=777 $(NOSDIR)/spool
	$(MKDIR) --mode=777 $(NOSDIR)/public
	$(MKDIR) --mode=777 $(NOSDIR)/finger
	$(MKDIR) --mode=777 $(NOSDIR)/spool/mail
	$(MKDIR) --mode=777 $(NOSDIR)/spool/mqueue
	$(MKDIR) --mode=777 $(NOSDIR)/spool/help
	$(MKDIR) --mode=777 $(NOSDIR)/spool/info
	$(MKDIR) --mode=777 $(NOSDIR)/spool/news
	$(MKDIR) --mode=777 $(NOSDIR)/spool/signatur
	$(MKDIR) --mode=777 $(NOSDIR)/spool/cmds
	
install:
	cp -f $(NOS) $(NOSDIR)
	cp -f ctlcheck $(NOSDIR)
	cp -f buildctl $(NOSDIR)


touch:
	-@touch *.o
	-@touch *.a
	-@touch ctlcheck buildctl deldep mkvers


vertest:
	@echo VERSION = $(VERS)


dummy:
#
# include a dependency file if one exists
#
ifeq (.depend,$(wildcard .depend))
include .depend
endif


