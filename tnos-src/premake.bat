@echo off
echo Preparing your TNOS source tree for initial 'make'....
echo.

echo First step: remove any files that need to be customized for your site
echo 	Deleting 'config.h', just in case it exists
del config.h
echo 	Deleting 'catalog.h', just in case it exists
del catalog.h
echo 	Deleting 'hardware.h', just in case it exists
del hardware.h
echo.

echo Second step: setup OS-dependent Makefile for MSDOS
echo 	Creating Makefile from makefile.dos
copy /Y makefile.dos makefile >nul
echo.

echo Third step: create initial 'make.inc' and 'depend' files (blank)
echo. >depend
echo. >make.inc
echo.

echo Premake complete!
