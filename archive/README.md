# Archive

Material that goes with TNOS but is not part of its source tree. All of it
was gathered in December 2026, when this repository's history was rebuilt
from archives that other people had preserved.

| Folder | What is in it |
|---|---|
| `lantz.com-ftp/` | Files distributed beside TNOS on the author's FTP area, from Wayback Machine captures of 2003 and 2004. It has its own README and manifest. |
| `faq/` | The TNOS Frequently Asked Questions, version 0.2 (November 1995), by Mike Dent, as HTML, PostScript and text, with its Linux Software Map entry. From the Internet Archive item `tnos-historical-source-code`. |
| `papers/` | Papers and an article by Brian Lantz, KO4KS. See below. |
| `recovery-scripts/` | The scripts that rebuilt this repository and its two companions, `tpp` and `cbs`. See below. |

## Papers

| File | What it is |
|---|---|
| `DCC1993-NetworkInformationService-KO4KS.pdf` | "Network Information Services", from the 12th ARRL Digital Communications Conference, 1993. It introduces the TNOS information server and the TScript language. |
| `DCC1993-NetworkingANSI-Color-KO4KS.pdf` | "Networking ANSI Color Graphics", from the same conference. |
| `ax25l2v2-extensions-q-bit-support-ko4ks-w2vy-1996.pdf` | "AX25L2V2 Extensions for Q Bit Support", February 1996, with W2VY. |
| `q-bit-data-format-ax25-packet-networks-ax29-ko4ks-w2vy-1996.pdf` | "Q Bit Data Format for AX.25 Packet Networks (AX.29)", February 1996, with W2VY. |
| `linux-journal-1995-hamming-it-up-on-linux.html` | "Hamming It Up On Linux", Linux Journal, 1995, as the page was saved from linuxjournal.com/article/1071. |

The four PDFs come from the Internet Archive.

## Recovery scripts

These are kept as a record of how the histories were put together. They
expect the downloaded archives in a `downloads/` folder beside them and
the unpacked releases in `rel/`, and will not run from this folder as it
stands.

| Script | What it does |
|---|---|
| `build-tnos-full.sh` | Makes one commit for each release archive from 1.00 to 2.30 and places them beneath the 2.40 commit and the history converted from CVS. |
| `verify-tnos-full.sh` | Checks each release commit against its unpacked archive, and the later commits against the first conversion. |
| `build-tpp.sh` | Builds the `tpp` repository: releases 1.13 and 1.14, the three official patches, the TACS specification and the 1998 project pages. |
| `build-cbs.sh` | Builds the `cbs` repository from `cbs1.00.tgz`. |
