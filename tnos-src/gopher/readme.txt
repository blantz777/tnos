I have ported Chris McNeil's gopher server from KA9Q NOS 1.11cj to
JNOS 1.10g. The only thing I did was to copy the gopher.c dbf.h and
dbf.c files from KA9Q distribution and change a few definitions in
some of the JNOS files and add the necessary gopher commands. So, I
don't deserve any credit for it. I do not know much about the code
either.

I could not test it very extensively. This server, where you took
this file, is an 8086 running this version of JNOS. It has only an
ethernet card. So, I have only compiled the TCP servers like telnet,
ftp, gopher, smtp, pop3, finger. As far as I can tell, it works.

To make this version of JNOS, fetch JNOS 1.10g from ftp.ucsd.edu and
jnosx1.zip file from ftp.econ.pitt.edu (via gopher). Replace the
same named files from JNOS 1.10g distribution with the ones from
jnosx1.zip. Edit the makefile, and the config.h files for your
preferences. And make.

OF COURSE, THERE IS NO KIND OF WARRANTY FOR THIS SOFTWARE. USE IT ON
YOUR OWN RISK. OBSERVE THE COPYRIGHT NOTICES IN INDIVIDUAL SOURCE
FILES. 


Selcuk Ozturk
Economics Dept.
University of Pittsburgh
Pittsburgh, PA 15260

e-Mail: seost2@pitt.edu

