/* This is a junky piece of C designed to take a uuencoded file
   as the first parameter and decode it into the file given as
   the second parameter. there is no error checking or other
   warning if it encounters a problem. The purpose of this
   program is to act as a simple bootstrap to enable the initial
   transfer of a file to allow more advanced binary transfers.

   In particular, note that the first line of the file to be
   decoded should be the 'begin' line produced by a uuencode.

   This code (for what it is worth) is Copyright 1990, by
   David R. Evans, NQ0I.

*/

#define byte unsigned char

#include <stdio.h>
#ifdef __bsdi__
#include <stdlib.h>
#endif
#include <string.h>

#if !defined(_lint) && !defined(MSDOS)
static char rcsid[] OPTIONAL = "$Id: uudecode.c,v 1.6 1996/06/22 18:20:37 root Exp root $";
#endif

int
main(int argc, char *argv[])
{
char line[100];
FILE *infile, *outfile;
long linecount = 1;
  
	if (argc != 3)	{
		printf ("Usage: uudecode fromfile tofile\n\a");
		exit (1);
	}
	
	/* open the files */
	infile = fopen(argv[1], "rt");
	outfile = fopen(argv[2], "wb");

	/* skip the first (begin) line */
	(void) fgets(line, 100, infile);

	/* decode the remainder of the file */
	while ((void)fgets(line, 100, infile), strncmp(line, "end", 3))	{
		int n_to_write, n_to_read, n_reads, n, m;
		byte b[4], out[3];

		if (!(++linecount % 10))
			printf ("Processing line #%ld...\n", linecount);
		n_to_write = (int)line[0] - 32;
		n_to_read = ((n_to_write + 2) / 3) * 4;
		if(strlen((char *)line) - 2 < (unsigned int) n_to_read)	/* EOF apparently */
			n_to_read = 0;
		n_reads = n_to_read / 4;
		for (n = 0; n < n_reads; n++)	{
			for (m = 0; m < 4; m++)
				b[m] = (unsigned char) line[1 + 4 * n + m] - 32;

			/* now do the actual decode */
			out[0] = (unsigned char) (b[0] << 2) | ((b[1] & 0x30) >> 4);
			out[1] = ((b[1] & 0x0f) << 4) | ((b[2] & 0x3c) >> 2);
			out[2] = ((b[2] & 0x03) << 6) | (b[3]);
			if(n_to_write > 3)
				for (m = 0; m < 3; m++)
					fputc(out[m], outfile);
			else
				for (m = 0; m < n_to_write; m++)
					fputc(out[m], outfile);
			n_to_write -= m;
		}
	}
	(void) fclose (outfile);
	(void) fclose (infile);
	return 0;
}

