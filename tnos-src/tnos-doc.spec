Name: tnos-doc
Distribution: Tampa NOS
Vendor: Brian A. Lantz
Version: RPMV
Release: RPMR
Group: Application/Ham
Copyright: Free for Amateur Radio and Educational purposes
BuildRoot: /tmp
AutoReqProv: no
Summary: TNOS RPMVRPMS Documentation Files

%description
---------------------------------------------------------------------

              Tampa NOS (TNOS) - Release RPMVRPMS

There are three packages available for TNOS. The first is the package
containing the source code for TNOS RPMVRPMS. The second is the package which
all TNOS base files, executables (for Linux) sample configuration files
and documentation files.

This package contains the documentation files (which are also included in the
first package).

To install this package, you do:

	rpm -i tnos-doc-RPMV-RPMR.i386.rpm

---------------------------------------------------------------------

%install
if [ ! -e /tmp/usr/doc ]
then
	mkdir -p /tmp/usr/doc
fi
ln -s /dos/nos.lnx/doc /tmp/usr/doc/tnos

%clean
rm -rf /tmp/usr

%files
%doc /usr/doc/tnos/*
