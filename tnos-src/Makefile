#
# Makefile for Tampa Network Operating System (TNOS)
#

##############################################################################
#                                                                            #
# The values in this Makefile SHOULD NOT need to be altered, and temptation  #
# to do so should be resisted. Doing so will make it easier to have major    #
# problems down the road as you upgrade to later versions.                   #
#                                                                            #
# Instead, all local customizations should be placed in a separate file,     #
# named 'make.inc'. This file (if it exists) is included in the processing   #
# of this Makefile, and anything in that file can override settings in       #
# this file.                                                                 #
#                                                                            #
# Just say NO to editing the Makefile! If the author can resist the          #
# temptation, so can you ;-)                                                 #
#                                                                            #
# There ARE notes throughout this Makefile as to things that you MAY wish    #
# to override in 'make.inc', so you are encouraged to look through here, and #
# build your own 'make.inc' as needed.                                       #
#                                                                            #
##############################################################################


#######################
#                     #
#  Version Variables  #
#                     #
# DO NOT change these #
#                     #
#######################

VERSION = 3
RELEASE = 0
LEVEL = 0

# This defines whether this is a beta-test version or not. Make it blank
# for release level compiles
BETA = # -DBETA

ifdef BETA
# This is either 'a' for alpha, 'b' for beta, 'pl' for a interim patch
# level, or ignored for release level compiles
SUBTYPE = a

# This will be ignored for release level compiles
SUBLEVEL = 3
endif

VSTR = $(VERSION).$(RELEASE)$(LEVEL)$(SUBTYPE)$(SUBLEVEL)
DVSTR = $(VERSION)$(RELEASE)$(LEVEL)
VERS = $(BETA) -DVERSION=\"$(VSTR)\"

ifeq ($(strip $(BETA)),)
VERS := $(VERS) -DNDEBUG
endif

LASTVSTR  = 2.40
LASTDVSTR = 240


#######################
#                     #
#  Compiler Variables #
#                     #
#######################

#
# Defines whether or not you are using GCC 2.6.x (or greater)
# which support ELF *and* a.out - Redefine this in 'make.inc' to
# 'USEELF = 1' if you have a system that compiles BOTH ELF and a.out.
#
# Use this for GCC 2.5.x or for 2.6.x a.out-only compiler setup, or
# for an ELF-only setup
#
# This variable is ONLY used to help determine the flags for the CC variable
# for systems that can compile both types of executable formats.
#
USEELF =

#
# Linking type - default is static linking - For dynamic linking, redefine
# this in 'make.inc' as 'LTYPE ='
#
LTYPE = -static


#######################
#                     #
# Commands/Parameters #
#                     #
#######################

#
# Executable command names
#
# These are processed BEFORE the inclusion of any 'make.inc' files, to allow
# you to easily override them to your needs.
#
# NOTE: If you alter the USEELF variable, you *MAY* wish to
# also change the definition for CC in your 'make.inc' file.
#
ifeq (USEELF,1)
CC		= gcc -b i486-linuxaout
else
CC		= gcc
endif
RM		= rm -f
AR		= ar rc
MV		= mv -f
MKDIR		= mkdir
RANLIB		= ranlib
CHMOD		= chmod
CHOWN		= chown
CHGRP		= chgrp
INSTALL		= install -c
STRIP		= true
COFF2EXE	= true
TCL		= tclsh
C2MAN		= c2man ${VERS} ${PATCHES} -DOPTIONAL="" -DUNIX -oman/man3 \
		    -DNOSDIR=\"$(NOSDIR)\" ${ICURSES} ${ISQL} \
		    "-MTNOS Development Manual"
C2MAN_AUTO	= ${C2MAN}
JAVA		= java
JAVAC		= javac
SSH		= ssh
SCP		= scp
POSTPROCESS	= true

FTPBASE		= ~ftp/tnos
RMTFTPBASE	= /nos/public/tnos
FTPHOME		= /nos/ftp
LINUX_STAGING   = /dos/nos.lnx
LINUX_FTP	= ${FTPBASE}/unix
MAN_FTP		= ${FTPBASE}/man
FTPHOST		= gateway

CVS		= cvs
CVSCOMPRESS	= 5
CVSUSER		= anonymous
CVSHOME		= cvs.sourceforge.net
CVSDIR		= /cvsroot/tnos
CVSAUTH		= pserver
CVSROOT		= :${CVSAUTH}:${CVSUSER}@${CVSHOME}:${CVSDIR}
CVSPROJECT	= tnos-src

CO		= co
CI		= ci
RCS		= rcs
COFLAGS		= -q -M

DIRMODE		= 777
DIROWNER	= root
DIRGROUP	= root
CATALOGPADDING  = 0
JOBS		= 1
LDP_DSL		= /usr/share/sgml/docbook/dsssl-stylesheets-1.64/html/ldp.dsl


#######################
#                     #
#  Supported Patches  #
#                     #
#######################

#
# Supported patches are:
#
# -DUSE_SETSTACK	Use the WAMPES setstack() tasking method
# -DDUMP_CORE		Don't try to recover cleanly after a system fault
#
PATCHES = 

#
# Change this to 'SETSTACK= setsp.o' in 'make.inc' if you redefine PATCHES to
# use -DUSE_SETSTACK. NOTE: PATCHES and SETSTACK **MUST** agree on
# whether or not SETSTACK is being used.
#
SETSTACK= 



#######################
#                     #
#   Curses Library    #
#                     #
#######################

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
# curses.h will be used.
#
# The default is now for the newer ncurses (or regular curses) where the
# header file is /usr/include/curses.h and the library is libncurses (in the
# normal library path.
#
# FreeBSD installs ncurses in /usr/include, so for that OS, you will want
# to override these lines in 'make.inc'
#
ICURSES =
LCURSES = -lncurses


#######################
#                     #
#     SQL Library     #
#                     #
#######################

#
# Location of the needed SQL library, if you are using the SQL support.
# If SQL is NOT defined for your compile, redefine the next two lines in
# 'make.inc' as 'LSQL=' and 'ISQL='. If you ARE using SQL, then make sure
# that the LSQL and ISQL lines point to the location of your SQL library,
# and the directory with any needed include files for you SQL library.
# If they do not, override these lines in 'make.inc'.
#
LSQL = -L/usr/local/Minerva/lib -lmsql
ISQL = -I/usr/local/Minerva/include


#######################
#                     #
# Warnings -- friends #
#                     #
#######################

#
# Warnings --- disable for less noise, enable for more certainty :-)  gcc will
# whine about things like partly bracketed initializers if you specify -W, but
# this can be ignored unless you're trying to port JNOS to VMS....
#
# TNOS/Linux is much cleaner in this area, but there are some portability
# warnings still (-Wtraditional) and some non-globally-prototyped functions.
#
WARNINGS = -W -Wall -Wcast-align -Waggregate-return -Wstrict-prototypes \
	-Wmissing-prototypes -Wnested-externs -Wcomment -Winline \
	-Wwrite-strings $(TOUGHWARNINGS) $(OPTIONAL)


TOUGHWARNINGS = -Wshadow    # -Wtraditional -Wredundant-decls -Werror -Wconversion -Wpointer-arith 


#
# If you are using a GCC compiler 2.7.0 or greater, you will want to
# keep this next line as it is. You will not get the warnings about 
# unused parameters to functions. If you are using a non-GCC compiler
# (or a version prior to GCC 2.7.0) override this line in 'make.inc' to
# 'OPTIONAL = "-DOPTIONAL="'
#
OPTIONAL = "-DOPTIONAL=__attribute__ ((unused))"


#######################
#                     #
#     OPTIMIZATION    #
#                     #
#######################

#
# This should normally be fine, but if you encounter unusual errors compiling,
# and the code LOOKS good, try redefining this in 'make.inc' as 'OPTIMIZE='
#
OPTIMIZE = -O2 -Wuninitialized 



#######################
#                     #
# Debugging Variables #
#                     #
#######################

#
# The following definition can be used to compile in code to help profile
# the performance of TNOS. I do NOT suggest it's use in real-world situations,
# as it adds to the size of the executable, uses more memory, and slows down
# the execution of the program. If you DO wish to use it, though, then
# override it in 'make.inc' as 'PROFILE = -pg'
#
PROFILE =


#
# I strongly advise leaving the debugging information in, because this is NOT
# production-quality code.  -g1 instead of -g3 will make nos smaller, however,
# and leaving off -g entirely will make it a LOT smaller.
#
# I *DO*, though, remove the debugging info from official distribution
# executables, in the interest of keeping download sizes smaller.
#
# The DBGLIB could be overriden in 'make.inc' to 'DBGLIB=-lefence' to compile
# using the publicly available memory debugging tool 'Electric Fence', or
# for other debugging libraries. 'Electric Fence' is not required for TNOS.
#
DEBUG =  $(PROFILE) -g3
DBGLIB =


#
# This is to allow using a custom malloc library, either for debugging,
# or to replace a buggy (or suspected buggy) malloc library. To disable
# this and use the system's normal malloc library, set 'MALLOC='. To
# enable the included malloc library, set 'MALLOC=rmalloc.o'.
#
# To enable malloc debugging, set 'TNOS_MALLOC=-DTNOS_MALLOC'.
# As this is, you will use the system's malloc library, with debugging off.
#
MALLOC =
TNOS_MALLOC =


#
# This is for use in testing.  Don't worry about it unless you want to be
# able to build custom versions.
#
NOS = tnos
NOSEXT =



###############
#             #
# Directories #
#             #
###############

#
# These define the root directory that you want TNOS installed into. You
# *WILL* want to override these in 'make.inc', if you wish to install TNOS
# anywhere else but '/nos'.
#
NOSDIR = /nos
NOSDIRSTR = /nos



#############################
#                           #
# User and System Overrides #
#                           #
#############################


#
# Include any files overridding any of these variables, if they exist
#
ifeq (make.inc,$(wildcard make.inc))
include make.inc
endif
ifeq (make.inc-${OSTYPE},$(wildcard make.inc-${OSTYPE}))
include make.inc-${OSTYPE}
endif



####################################################
#                                                  #
# No user overridable variables beyond this point! #
#                                                  #
# Don't touch! This means you!                     #
#                                                  #
####################################################


CDEPFLAGS = $(LTYPE) -DUNIX $(ICURSES) $(ISQL)
RCSFILELIST= *.[ch] *.dat *.in *.tcl *.chk *.hlp configure* makefile.* README* *make.inc* kbraw.s makeinc.dos makefile.all



############################
#                          #
# The primary targets used #
#                          #
############################


include makefile.all

$(NOS): improper catalog.h $(REQUIRED)
	${MAKE} -j $(JOBS) $(LIBS)
	echo --- Indexing All Archives
	$(RANLIB) $(LIBS)
	if [ -f $(NOS) ] ; \
	then \
		$(MV) $(NOS)$(NOSEXT) $(NOS).bak; \
	fi
	echo --- Linking: $(NOS)
	$(CC) $(CFLAGS) -o $(NOS) $(REQUIRED) $(LIBS) $(LCURSES) $(DBGLIB) $(LSQL) $(SYSLIBS)
	-./mkvers $(NOSDIR)
	${POSTPROCESS}
#	echo --- Removing unneeded RCS files
#	rcsclean $(RCSFILELIST)


##############################################
#                                            #
# Definition for making certain header files #
#                                            #
##############################################


hardware.h: unix.h
	cp unix.h hardware.h

config.h: mkconfig.tcl config.in
	NOSDIR=${NOSDIR} RELEASE=$(VSTR) $(TCL) mkconfig.tcl

catalog.h: catalog.dat buildcat
	./buildcat ${CATALOGPADDING}

make.inc:
	./build-make.inc
	

##########################
#                        #
# Administrative targets #
#                        #
##########################


zapVersion:
	echo --- Removing Version-specific object files
	-$(RM) mkvers mkvers.exe version.o mailbox.o catalog.o register.o

clean:
	$(RM) *.[oa] setsp.s $(MISCEXE) mkvers $(NOS).bak $(CYGEXE)

realclean: clean
	$(RM) config.h hardware.h .depend
	$(RM) $(NOS) $(NOS).bak

mostlyclean: clean
	$(RM) .depend
	$(RM) $(NOS) $(NOS).bak

depend dep: hardware.h config.h catalog.h
	echo --- Determining Dependencies
	$(CC) -MM $(CDEPFLAGS) $(PATCHES) *.c >.depend

initial:
	test -d $(NOSDIR) || \
	  $(MKDIR) $(NOSDIR) && \
	  $(CHMOD) $(DIRMODE) $(NOSDIR)
	for d in etc spool public finger spool/mail spool/mqueue etc/help \
		   spool/info spool/news spool/signatur spool/cmds \
		   autoexec autoexec/autoconf ; do \
	    test -d $(NOSDIR)/$$d || \
	  	$(MKDIR) $(NOSDIR)/$$d && \
		$(CHMOD) $(DIRMODE) $(NOSDIR)/$$d ; \
	done
	-$(CHOWN) -R $(DIROWNER) $(NOSDIR)
	-$(CHGRP) -R $(DIRGROUP) $(NOSDIR)
	
install:
	$(INSTALL) $(NOS) $(NOSDIR)
	$(INSTALL) ctlcheck $(NOSDIR)
	$(INSTALL) buildctl $(NOSDIR)
	$(INSTALL) buildcat $(NOSDIR)
	$(INSTALL) buildwp $(NOSDIR)
	$(INSTALL) lscookie $(NOSDIR)
	$(INSTALL) checkcat $(NOSDIR)
	$(INSTALL) cnvfwd $(NOSDIR)
	$(INSTALL) mkvers $(NOSDIR)
	$(INSTALL) statconv $(NOSDIR)
	$(INSTALL) tnosmap $(NOSDIR)
	if [ "x$(WSOCKLIST)" != "x" ]; then $(INSTALL) $(WSOCKLIST) $(NOSDIR);fi
	cp -f autoconf/*.nos $(NOSDIR)/autoexec/autoconf
	cp -f autoconf.sh $(NOSDIR)/etc
	chmod 755 $(NOSDIR)/etc/autoconf.sh
	if [ -e autorun.sh ]; then cp -f autorun.sh $(NOSDIR)/etc; \
		chmod 755 $(NOSDIR)/etc/autorun.sh; fi


touch:
	-touch config.h catalog.h
	-touch *.o
	-touch *.a
	-touch ctlcheck buildctl deldep mkvers


tgz: 	ftpdirs
	-rm -f ${LINUX_FTP}/Tnos-$(VSTR)-src.tar.gz
	echo --- Adding source files to TAR.GZ file
	tar czf ${LINUX_FTP}/Tnos-$(VSTR)-src.tar.gz README* *.[ch] configure* \
		makefile.[adu]* config.[chi]* catalog.dat *.in \
		*.tcl build-make.inc make.inc-* makeinc.dos kbraw.s

patch:	ftpdirs
	if [ ! -f patch.kit ] ; \
	then \
		touch patch.kit; \
	fi
	-diff -C 2 -P -w -X patch.kit old . >${LINUX_FTP}/Tnos-$(VSTR)-src-diff

patch.gz: patch
	gzip ${LINUX_FTP}/Tnos-$(VSTR)-src-diff

applypatch:
	-patch -p1 -s -l <patchkit*
	-rm patchkit*

cleanpatch:
	-rm *.orig

rcs-co:
	$(CO) $(COFLAGS) -l RCS/*.[ch],v RCS/*.in,v RCS/*.tcl,v \
		catalog.dat RCS/README* RCS/kbraw.s,v RCS\Makefile,v \
		RCS/makefile.[adu]*,v RCS/configure*,v RCS/make.inc-*,v \
		config.chk make.inc config.hlp build-make.inc makeinc.dos
	-touch config.h

rcs-ci:
	$(CI) "-mInterim checkin $(VSTR)" $(RCSFILELIST)

rcs-update:
	$(CI) -l "-mInterim checkin $(VSTR)" $(RCSFILELIST)

rcs-set:
	echo --- Setting all source files to Release$(VERSION)_$(RELEASE)$(LEVEL)$(SUBTYPE)$(SUBLEVEL)
	$(RCS) -q -nRelease$(VERSION)_$(RELEASE)$(LEVEL)$(SUBTYPE)$(SUBLEVEL): RCS/* >/dev/null

rcs-clean:
	rcsclean -u $(RCSFILELIST) Makefile

rcs-base:
	$(CO) $(COFLAGS) config.h mkconfig.tcl config.in config.hlp
	-touch config.h

unlock:
	rcs -u *.[ch] *.dat *.in *.tcl *.chk makefile* makeinc.dos

cvs-login:
	# CVSROOT environment variable must already be set
	echo --- Logging into CVS at ${CVSHOME} as user ${CVSUSER}
	${CVS} -d ${CVSROOT} login

cvs-co:
	# CVSROOT environment variable must already be set
	# and a cvs-login target (or equivalent) must have preceeded it
	echo --- Checking out all source files via CVS
	(cd ..;${CVS} -z ${CVSCOMPRESS} -d ${CVSROOT} checkout ${CVSPROJECT})
	-touch config.h

cvs-ci: cvs-update
	# CVSROOT environment variable must already be set
	# and a cvs-login target (or equivalent) must have preceeded it
	${CVS} -z ${CVSCOMPRESS} -d ${CVSROOT} commit

cvs-update:
	# CVSROOT environment variable must already be set
	# and a cvs-login target (or equivalent) must have preceeded it
	${CVS} -z ${CVSCOMPRESS} -d ${CVSROOT} update

cvs-set:
	echo --- Setting all source files to Release$(VERSION)_$(RELEASE)$(LEVEL)$(SUBTYPE)$(SUBLEVEL)
	${CVS} -z ${CVSCOMPRESS} -d ${CVSROOT} -Q tag -F Release$(VERSION)_$(RELEASE)$(LEVEL)$(SUBTYPE)$(SUBLEVEL); # >/dev/null

cvs-patch:
	-cvs -z ${CVSCOMPRESS} -d ${CVSROOT} -Q diff -C 2 -w -l >Tnos-$(VSTR)-src-diff
	if [ -n "`grep "Index:" Tnos-$(VSTR)-src-diff`" ]; \
	then \
		grep -n "Index:" Tnos-$(VSTR)-src-diff | head -n 1| cut -d ":" -f 1 >tmpcount; \
		expr `cat tmpcount` - 1 >tmpcount2 ; \
		rm -f tnospatch?? tmpcount ; \
		split -l `cat tmpcount2` Tnos-$(VSTR)-src-diff tnospatch ; \
		rm -f tmpcount2 tnospatchaa ; \
		cat tnospatch* >Tnos-$(VSTR)-src-diff ; \
		rm -f tnospatch?? ; \
	else \
		echo "" >Tnos-$(VSTR)-src-diff ; \
	fi

cvs-patch.gz: patch
	gzip Tnos-$(VSTR)-src-diff

makeman:
	echo --- Creating MAN pages from the C files
	for fname in `ls *.c | grep -v setsp | grep -v netdump | grep -v mboxcmd` ; do \
		${C2MAN} $${fname}; \
	done

tnosman:	ftpdirs
	# make man page
	echo "--- Creating  MAN version of MAN page from DocBook source file"
	rm -f ${MAN_FTP}/*
	cp tnos.sgml ${MAN_FTP}
	cd ${MAN_FTP} ; \
	docbook2man tnos.sgml >/dev/null 2>&1 ; \
	mv tnos*.1 tnos.1 ; \
	rm manpage.*
	# make PS version
	echo "--- Creating   PS version of MAN page"
	cd ${MAN_FTP} ; \
	groff -Tps -mandoc tnos.1 >tnos.ps
	# make HTML version
	echo "--- Creating HTML version of MAN page"
	cd ${MAN_FTP} ; \
	docbook2man -o . -b html -d ${LDP_DSL}#html tnos.sgml  >/dev/null 2>&1
	# make TXT version
	echo "--- Creating  TXT version of MAN page"
	cd ${MAN_FTP} ; \
	nroff -man tnos.1 >tnos.txt ; \
	mv tnos.1 tnos.man
	cp -f ${MAN_FTP}/tnos.man tnos.1

makecat:	tnosman
	echo --- Creating CAT versions of the MAN files
	cp -f ${MAN_FTP}/tnos.txt man/cat1/tnos.1
	rm -f man/cat3/*
	( cd man/man3; \
	for fname in `ls *` ; do \
		nroff -man $${fname} >../cat3/$${fname}; \
	done )


manfiles: makeman makecat

release: 
	rm -f main.o
	$(MAKE) tgz

releasebase:	ftpdirs
#	echo --- Preparing CONFIG.CFG, NODE/VERSION.HLP for DOS base files archive
#	cp -f config.cfg.dos ${DOS_STAGING}/etc/config.cfg
##	cp /nos/etc/help/version.hlp ${DOS_STAGING}/etc/help/version.hlp
#	(cd ${DOS_STAGING}/etc/help; unix2dos version.hlp) 2>/dev/null
#	cp /nos/etc/help/node.hlp ${DOS_STAGING}/etc/help/node.hlp
#	(cd ${DOS_STAGING}/etc/help/; unix2dos node.hlp) 2>/dev/null
#	echo --- Preparing APRS documents for DOS base files archive
#	cp TNOSaprs.doc ${DOS_STAGING}/etc/help/TNOSaprs.doc
#	cp TNOSaprs.txt ${DOS_STAGING}/etc/help/TNOSaprs.txt
#	(cd ${DOS_STAGING}/etc/help/; unix2dos TNOSaprs.txt) 2>/dev/null
#	echo --- Preparing FEATURES.NEW and NEW2TN$(VSTR) for DOS base files archive
#	cp features.new ${DOS_STAGING}/features.new
#	(cd ${DOS_STAGING}; unix2dos features.new) 2>/dev/null
#	cp -f ${DOS_STAGING}/features.new ${DOS_FTP}/features.new
#	cp new2tn$(VSTR) ${DOS_STAGING}/doc/new2tn$(VSTR)
#	(cd ${DOS_STAGING}/doc; unix2dos new2tn$(VSTR)) 2>/dev/null
#	cp -f ${DOS_STAGING}/doc/new2tn$(VSTR) ${DOS_FTP}/new2tn$(VSTR)
#	echo --- Preparing SETUP.IN and MKSETUP.TCL for DOS base files archive
#	cp setup.in ${DOS_STAGING}/setup.in
#	(cd ${DOS_STAGING}; unix2dos setup.in) 2>/dev/null
#	cp mksetup.tcl ${DOS_STAGING}/mksetup.tcl
#	(cd ${DOS_STAGING}; unix2dos mksetup.tcl) 2>/dev/null
#	echo --- Preparing DOS executable for DOS base files archive
#	cp -f msdos/tnos ${DOS_STAGING}/tnos.exe
#	cp -f msdos/tnos ${DOS_FTP}/tnos.exe
#	echo --- Creating DOS base files archive
#	cd ${DOS_STAGING} ; \
#	rm -f ${DOS_FTP}/tnos$(DVSTR)b.zip ; \
#	zip -krqz ${DOS_FTP}/tnos$(DVSTR)b.zip * <info.$(VERSION)$(RELEASE)$(LEVEL)
	echo --- Preparing Linux executable for UNIX base files archive
	cp -f tnos ${LINUX_STAGING}/tnos
	strip ${LINUX_STAGING}/tnos
	echo --- Preparing CATALOG.CAT, CONFIG.CFG and NODE/VERSION.HLP for UNIX archive
	cp -f /nos/etc/catalog.cat ${LINUX_STAGING}/etc/catalog.cat
	cp -f /nos/etc/config.cfg ${LINUX_STAGING}/etc/config.cfg
	cp -f /nos/etc/help/version.hlp ${LINUX_STAGING}/etc/help/version.hlp
	cp -f /nos/etc/help/node.hlp ${LINUX_STAGING}/etc/help/node.hlp
	echo --- Preparing APRS documents for UNIX base files archive
	cp -f TNOSaprs.doc ${LINUX_STAGING}/etc/help/TNOSaprs.doc
	cp TNOSaprs.txt ${LINUX_STAGING}/etc/help/TNOSaprs.txt
	echo --- Preparing FEATURES.NEW and NEW2TN$(VSTR) for UNIX base files archive
	cp -f features.new ${LINUX_STAGING}/features.new
	cp -f features.new ${LINUX_FTP}/features.new
	cp -f new2tn$(VSTR) ${LINUX_STAGING}/doc/new2tn$(VSTR)
	cp -f new2tn$(VSTR) ${LINUX_FTP}/new2tn$(VSTR)
	echo --- Creating UNIX base files archive
	rm -f ${LINUX_FTP}/Tnos-$(VSTR).tar.gz
	cd ${LINUX_STAGING} ; tar czf ${LINUX_FTP}/Tnos-$(VSTR).tar.gz *

releasedoc:	ftpdirs
#	echo --- Creating DOS doc files archive
#	cd ${DOS_STAGING}/doc ; \
#	rm -f ${DOS_FTP}/tnos${DVSTR}d.zip ; \
#	zip -krq ${DOS_FTP}/tnos${DVSTR}d.zip *
	echo --- Creating UNIX doc files archive
	rm -f ${LINUX_FTP}/Tnos-$(VSTR)-doc.tar.gz
	cd ${LINUX_STAGING}/doc ; tar czf ${LINUX_FTP}/Tnos-$(VSTR)-doc.tar.gz *

releaseman:	ftpdirs
	echo --- Creating UNIX MAN archive
	rm -f ${LINUX_FTP}/Tnos-$(VSTR)-man.tar.gz
	tar czf ${LINUX_FTP}/Tnos-$(VSTR)-man.tar.gz man

new2tn:	rn releasenotes
	cp -f ${FTPBASE}/TDP/ReleaseNotes/Release$(VSTR)/tn$(VERSION)_$(RELEASE)$(LEVEL).txt new2tn$(VSTR)
	echo "Welcome to TNOS release $(VSTR)" >features.new
	cat features.new_header new2tn$(VSTR) >>features.new

clearrn:
	echo --- Removing previous contents of staging directory
	rm -f ${FTPBASE}/TDP/ReleaseNotes/Current/*

currentrn:
	echo --- Copying current Release Notes to staging directory
	rm -f ${FTPBASE}/TDP/ReleaseNotes/Current/Current.db
	sed -e "s/DATE GOES HERE/`date "+%d %B %Y"`/" ReleaseNotes.db >${FTPBASE}/TDP/ReleaseNotes/Current/Current.db
	chmod 644 ${FTPBASE}/TDP/ReleaseNotes/Current/Current.db

#########################################################################
#                                                                       #
# Compiling docbook sgml releasenotes requires (in addition to docbook, #
# jade, etc) the ldp.dsl file from the Linux Documentation Project.     #
# This can be found at http://www.linuxdoc.org/authors/tools/ldp.dsl    #
#                                                                       #
#########################################################################
convert.class: convert.java
	echo --- Compiling: convert.java
	${JAVAC} -d . convert.java

rntest: clearrn currentrn
	echo --- Testing current Release Notes by creating HTML output
	cd ${FTPBASE}/TDP/ReleaseNotes/Current; \
	rm -rf *.html *.gif ; \
	jw -f docbook -b html -o . -d ${LDP_DSL}#html Current.db

rn:	convert.class clearrn currentrn
	cd ${FTPBASE}/TDP/ReleaseNotes/Current; \
	echo --- Creating HTML version of current Release Notes ; \
	rm -rf *.html *.gif ; \
	jw -f docbook -b html -o . -d ${LDP_DSL}#html Current.db >/dev/null ; \
	echo "--- Creating   PS version of current Release Notes" ; \
	db2ps -o . -d ${LDP_DSL}#print Current.db >/dev/null ; \
	echo "--- Creating  PDF version of current Release Notes" ; \
	db2pdf -o . -d ${LDP_DSL}#print Current.db >/dev/null ; \
	echo "--- Creating  RTF version of current Release Notes" ; \
	db2rtf -o . -d ${LDP_DSL}#print Current.db >/dev/null ; \
	echo "--- Creating  DVI version of current Release Notes" ; \
	db2dvi -o . -d ${LDP_DSL}#print Current.db >/dev/null ; \
	echo "--- Creating  TXT version of current Release Notes" ; \
	pdftotext Current.pdf ; \
	mv Current.txt Current.tmp; \
	chmod 644 * ; \
	chmod 654 *.html
	${JAVA} -cp . convert ${FTPBASE}/TDP/ReleaseNotes/Current/Current.tmp \
		${FTPBASE}/TDP/ReleaseNotes/Current/Current.txt
	rm -f ${FTPBASE}/TDP/ReleaseNotes/Current/Current.tmp
	echo --- Removing current releasenotes from ${FTPHOST} ftp site, if needed
	${SSH} ${FTPHOST} "rm -rf ${RMTFTPBASE}/TDP/ReleaseNotes/Current/*"
	echo --- Sending current releasenotes to ${FTPHOST} ftp site
	${SCP} ${FTPBASE}/TDP/ReleaseNotes/Current/* ${FTPHOST}:${RMTFTPBASE}/TDP/ReleaseNotes/Current
	echo --- Fixing the permissions on current releasenotes at ${FTPHOST} ftp site
	${SSH} ${FTPHOST} "chmod 644 ${RMTFTPBASE}/TDP/ReleaseNotes/Current/*; chmod 654 ${RMTFTPBASE}/TDP/ReleaseNotes/Current/*.html"

releasenotes: convert.class
	echo --- Copying current Release Notes for Release $(VSTR)
	cd $(FTPBASE)/TDP/ReleaseNotes; \
	rm -rf Release$(VSTR); \
	mkdir Release$(VSTR); \
	chmod 755 Release$(VSTR); \
	cd Release$(VSTR); \
	cp ../Current/Current.db tmp; \
	sed -e "s/v0.01/v1.00/" -e "s/Next Release/Release $(VSTR)/" tmp >tn$(VERSION)_$(RELEASE)$(LEVEL).db; \
	rm -f tmp ; \
	echo --- Creating HTML version of Release Notes for Release $(VSTR) ; \
	jw -f docbook -b html -o . -d ${LDP_DSL}#html tn$(VERSION)_$(RELEASE)$(LEVEL).db >/dev/null ; \
	echo "--- Creating   PS version of Release Notes for Release $(VSTR)" ; \
	db2ps -o . -d ${LDP_DSL}#print tn$(VERSION)_$(RELEASE)$(LEVEL).db >/dev/null; \
	echo "--- Creating  PDF version of Release Notes for Release $(VSTR)" ; \
	db2pdf -o . -d ${LDP_DSL}#print tn$(VERSION)_$(RELEASE)$(LEVEL).db >/dev/null ; \
	echo "--- Creating  RTF version of Release Notes for Release $(VSTR)" ; \
	db2rtf -o . -d ${LDP_DSL}#print tn$(VERSION)_$(RELEASE)$(LEVEL).db >/dev/null ; \
	echo "--- Creating  DVI version of Release Notes for Release $(VSTR)" ; \
	db2dvi -o . -d ${LDP_DSL}#print tn$(VERSION)_$(RELEASE)$(LEVEL).db >/dev/null ; \
	echo "--- Creating  TXT version of Release Notes for Release $(VSTR)" ; \
	pdftotext tn$(VERSION)_$(RELEASE)$(LEVEL).pdf ; \
	mv tn$(VERSION)_$(RELEASE)$(LEVEL).txt tn$(VERSION)_$(RELEASE)$(LEVEL).tmp; \
	chmod 644 * ; \
	chmod 654 *.html
	${JAVA} -cp . convert ${FTPBASE}/TDP/ReleaseNotes/Release$(VSTR)/tn$(VERSION)_$(RELEASE)$(LEVEL).tmp \
		${FTPBASE}/TDP/ReleaseNotes/Release$(VSTR)/tn$(VERSION)_$(RELEASE)$(LEVEL).txt
	rm -f ${FTPBASE}/TDP/ReleaseNotes/Release$(VSTR)/tn$(VERSION)_$(RELEASE)$(LEVEL).tmp
	echo --- Removing new releasenotes from ${FTPHOST} ftp site, if needed
	${SSH} ${FTPHOST} "rm -rf ${RMTFTPBASE}/TDP/ReleaseNotes/Release$(VSTR);mkdir ${RMTFTPBASE}/TDP/ReleaseNotes/Release$(VSTR)"
	echo --- Sending new releasenotes to ${FTPHOST} ftp site
	${SCP} $(FTPBASE)/TDP/ReleaseNotes/Release$(VSTR)/* ${FTPHOST}:${RMTFTPBASE}/TDP/ReleaseNotes/Release$(VSTR)
	echo --- Fixing the permissions on new releasenotes at ${FTPHOST} ftp site
	${SSH} ${FTPHOST} "chmod 644 ${RMTFTPBASE}/TDP/ReleaseNotes/Release$(VSTR)/*; chmod 654 ${RMTFTPBASE}/TDP/ReleaseNotes/Release$(VSTR)/*.html"

releaseall: cvs-set release Version new2tn manfiles releasebase releaseman releasedoc rpm

installrelease: releaseall
	echo --- Creating new release directory at ftp site
	# create temp file to pass on to ssh
	echo "rm -rf $(RMTFTPBASE)/release$(VSTR);" >tmpfile
	echo "mkdir $(RMTFTPBASE)/release$(VSTR);" >>tmpfile
	# creates with 600 permissions, initially
	echo "cd $(RMTFTPBASE); ln -s release$(VSTR) new; chmod 600 release$(VSTR);" >>tmpfile
	echo "sed -e s/${LASTVSTR}/${VSTR}/ release${LASTVSTR}/.message >new/.message;" >>tmpfile
	echo "chmod 444 new/.message;" >>tmpfile
	echo "cd new;" >>tmpfile
	echo "ln -s ../TDP .;ln -s ../faq .;" >>tmpfile
	echo "ln -s TDP/tnosfwd/tnosfwd.txt .;ln -s TDP/tscript/tscript.txt tscript.doc;" >>tmpfile
	echo "ln -s ../misc/cnvfwd .;" >>tmpfile
	echo "cp ${RMTFTPBASE}/current/unix/new2tn* .;" >>tmpfile
	echo "sed -e s/${LASTVSTR}/$(VSTR)/ -e s/${LASTDVSTR}/$(DVSTR)/ ${RMTFTPBASE}/current/unix/README >README;" >>tmpfile
	echo "sed -e s/${LASTVSTR}/$(VSTR)/ -e s/${LASTDVSTR}/$(DVSTR)/ ${RMTFTPBASE}/current/unix/tn-read.me >tn-read.me;" >>tmpfile
	echo "rm -f ${RMTFTPBASE}/TDP/man/*" >>tmpfile
	${SSH} ${FTPHOST} "`cat tmpfile`"
	rm -f tmpfile
	#
	echo --- Installing current MAN files to ftp site
	(cd ${MAN_FTP};${SCP} * ${FTPHOST}:${RMTFTPBASE}/TDP/man)
	#
	echo --- Installing source archives to ftp site
	(cd ${LINUX_FTP};${SCP} * ${FTPHOST}:${RMTFTPBASE}/new)
	#
	echo --- Setting permissions on new FTP directories and new current dir	
	${SSH} ${FTPHOST} "cd ${RMTFTPBASE};chmod 444 new/* TDP/man/*;rm current;ln -s release$(VSTR) current; rm new; chmod 755 release$(VSTR)"
	echo --- You can modify the README and tn-read.me files, if needed.
	echo --- Change the HTTP current-release number, now.
	echo --- And, change the headline_news.html info...
	echo --- ALSO, change the version info in the makefiles, at this time!


rpm:	rpmbase rpmdoc rpmcore

rpmcore: tgz
	echo --- Creating RPM core file
	cp -f ${LINUX_FTP}/Tnos-$(VSTR)-src.tar.gz /usr/src/redhat/SOURCES
	sed -e "s/RPMV/$(VSTR)/" -e "s/RPMR/release/" -e "s/RPMS//" tnos.spec >/tmp/tnos.spec
	if [ -d /nos ] ; \
	then \
		mv /nos /nos.orig; \
		mkdir /nos; \
		mkdir /nos/etc; \
		cp /nos.orig/etc/config.cfg /nos/etc; \
	fi
	rpm --quiet -ba /tmp/tnos.spec
	rm -rf /nos
	if [ -d /nos.orig ] ; \
	then \
		mv /nos.orig /nos; \
	fi
	cp -f /usr/src/redhat/SRPMS/tnos-$(VSTR)-release.src.rpm ${LINUX_FTP}
	rm /tmp/tnos.spec

rpmdoc:
	echo --- Creating RPM documentation file
	sed -e "s/RPMV/$(VSTR)/" -e "s/RPMR/release/" -e "s/RPMS//" tnos-doc.spec >/tmp/tnos-doc.spec
	rpm --quiet -ba /tmp/tnos-doc.spec
	cp -f /usr/src/redhat/RPMS/i386/tnos-doc-$(VSTR)-release.i386.rpm ${LINUX_FTP}
	rm /tmp/tnos-doc.spec

rpmbase:	$(NOS)
	echo --- Creating RPM base file
	sed -e "s/RPMV/$(VSTR)/" -e "s/RPMR/release/" -e "s/RPMS//" tnos-base.spec >/tmp/tnos-base.spec
	cp -f $(NOS) ${LINUX_STAGING}
	rpm --quiet -ba /tmp/tnos-base.spec
	cp -f /usr/src/redhat/RPMS/i386/tnos-base-$(VSTR)-release.i386.rpm ${LINUX_FTP}
	rm /tmp/tnos-base.spec

ftpdirs:
	if [ ! -d ${FTPBASE} ];   then mkdir ${FTPBASE};   fi
	if [ ! -d ${LINUX_FTP} ]; then mkdir ${LINUX_FTP}; fi
	if [ ! -d ${MAN_FTP} ];   then mkdir ${MAN_FTP};   fi
	if [ ! -d ${FTPBASE}/TDP/ReleaseNotes/Current ] ; \
	then \
		mkdir -p ${FTPBASE}/TDP/ReleaseNotes/Current; \
	fi

#######################################
#                                     #
# Special cases for certain *.c files #
#                                     #
#######################################


setsp.o: setsp.c
	echo --- Compiling: $<
	$(CC) -E $< >setsp.s; $(CC) -c setsp.s


#
# unix.o is special cased, because of a bug in GCC 4.6.x that improperly
# optimizes, causing CPU time to DEVOUR all available.
#
unix.o : unix.c
	echo --- Compiling: $<
	$(CC) -DUNIX $(DEBUG) $(PATCHES) $(WARNINGS) $(ICURSES) $(VERS) -c unix.c -o unix.o
	${C2MAN_AUTO} $< 2>/dev/null

#
# rmalloc.o is special cased, because the malloc.c included file doesn't
# compile properly if the -O2 flag is set. Also need TNOS_MALLOC flag
#
rmalloc.o : rmalloc.c
	echo --- Compiling: $<
	$(CC) -DUNIX $(TNOS_MALLOC) $(DEBUG) $(PATCHES) $(WARNINGS) $(ICURSES) $(VERS) -c rmalloc.c -o rmalloc.o
	${C2MAN_AUTO} $< 2>/dev/null

kernel.o : kernel.c
	echo --- Compiling: $<
	$(CC) -DUNIX $(TNOS_MALLOC) $(DEBUG) $(PATCHES) $(WARNINGS) $(ICURSES) $(VERS) -c kernel.c -o kernel.o
	${C2MAN_AUTO} $< 2>/dev/null




##################
#                #
# Explicit rules #
#                #
##################


.c.o:
	echo --- Compiling: $<
	$(CC) -c $(CPPFLAGS) $(CFLAGS) -o $@ $<
	${C2MAN_AUTO} $< 2>/dev/null


#
# and include a dependency file if one exists, which it SHOULD
#
ifeq (.depend,$(wildcard .depend))
include .depend
endif


.SILENT:


.PHONY: man makeman makecat improper


#
# finally, allow the user to define additional targets.
# this is done at the end, rather than in make.inc, to avoid
# having the default target of 'all' changed.
#
ifeq (make.end,$(wildcard make.end))
include make.end
endif

