#!/bin/bash
# Builds ~/tnos-recovery/tpp from the Internet Archive item
# tpp-tacs-convers-server-historical-source-code.
set -e
cd "$(dirname "$0")"
ROOT=$PWD
IA=$ROOT/downloads/ia-tpp
rm -rf tpp
git init -q -b master tpp
cd tpp
git config core.autocrlf false
WHO="Brian Lantz"
MAIL="blantz@users.sourceforge.net"

commit() {
  d=$1; msgfile=$2
  git add -A .
  GIT_AUTHOR_NAME="$WHO" GIT_AUTHOR_EMAIL="$MAIL" GIT_AUTHOR_DATE="$d" \
  GIT_COMMITTER_NAME="$WHO" GIT_COMMITTER_EMAIL="$MAIL" GIT_COMMITTER_DATE="$d" \
  git commit -q -F "$msgfile"
}

clear_tree() {
  find . -mindepth 1 -maxdepth 1 ! -name .git -exec rm -rf {} +
}

M=$ROOT/.tppmsg

tar xzf "$IA/tpp-convers-1.13.tar.gz"
cat > "$M" <<'EOF'
TPP 1.13 release

Tampa Ping-Pong converse server, the initial public release. Imported from
tpp-convers-1.13.tar.gz (1995-05-11), as preserved in the Internet Archive
item tpp-tacs-convers-server-historical-source-code.
EOF
commit 1995-05-11T12:00:00Z "$M"
git tag Release1_13

clear_tree
tar xzf "$IA/tpp-convers-1.14.tgz"
cat > "$M" <<'EOF'
TPP 1.14 release

Imported from tpp-convers-1.14.tgz (1995-06-16), as preserved in the
Internet Archive item tpp-tacs-convers-server-historical-source-code.
EOF
commit 1995-06-16T12:00:00Z "$M"
git tag Release1_14

patch -s -p0 < "$IA/release1.14patch1"
cat > "$M" <<'EOF'
TPP 1.14 patch 1

Applied the official patch file release1.14patch1 (1995-06-16) with
patch -p0.
EOF
commit 1995-06-16T21:00:00Z "$M"
git tag Release1_14_patch1

patch -s -p0 < "$IA/release1.14patch2"
cat > "$M" <<'EOF'
TPP 1.14 patch 2

Applied the official patch file release1.14patch2 (1995-06-17) with
patch -p0.
EOF
commit 1995-06-17T12:00:00Z "$M"
git tag Release1_14_patch2

patch -s -l -p0 < "$IA/release1.14patch3"
cat > "$M" <<'EOF'
TPP 1.14 patch 3

Applied the official patch file release1.14patch3 (1995-06-29) with
patch -l -p0: its context differs from the tree only in whitespace.
EOF
commit 1995-06-29T12:00:00Z "$M"
git tag Release1_14_patch3

mkdir -p doc/tacs doc/website-1998
cp -p "$IA"/TACSSpec.sgml "$IA"/TACSSpec.txt "$IA"/TACSSpec.ps doc/tacs/
cat > "$M" <<'EOF'
TACS draft protocol specification 0.01

The Tampa Advanced Converse Server was the planned successor to TPP. This
is the draft protocol specification of 1997-05-04 in its SGML source and
the text and PostScript renderings of the time. No TACS source was
recovered.
EOF
commit 1997-05-04T12:00:00Z "$M"

cp -p "$IA"/lantz-*.html doc/website-1998/
cat > "$M" <<'EOF'
Project pages from lantz.com, 1998

Four pages about TPP 1.13, TPP 1.14 and TACS 2.00 development, from a
Wayback Machine capture of lantz.com dated 1998-12-05.
EOF
commit 1998-12-05T12:00:00Z "$M"
rm -f "$M"
find . -name '*.orig' -o -name '*.rej' | grep -v '^./.git' || true
