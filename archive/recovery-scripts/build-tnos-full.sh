#!/bin/bash
# Rebuilds ~/tnos-recovery/tnos-full: one commit per TNOS release archive
# (1.00 to 2.30), placed beneath the 2.40 commit and CVS history in ./tnos.
set -e
cd "$(dirname "$0")"
ROOT=$PWD
rm -rf tnos-full stage
git clone -q tnos tnos-full
cd tnos-full
git remote remove origin
git config core.autocrlf false
git branch -q import-1.1.1 "$(git -C ../tnos rev-parse import-1.1.1)"
OLD240=$(git rev-parse Release2_40)
PARENT=""
WHO="Brian Lantz"
MAIL="blantz@users.sourceforge.net"
NODOC="Source only: no documentation archive for this release was found."

mk() {
  v=$1; d=$2; src=$3; note=$4
  S=$ROOT/stage/$v
  mkdir -p "$S"
  cp -Rp "$ROOT/rel/$v" "$S/tnos-src"
  if [ "$v" = 1.00 ]; then
    for f in "$S"/tnos-src/*; do
      b=$(basename "$f")
      l=$(echo "$b" | tr A-Z a-z)
      if [ "$b" != "$l" ]; then
        mv "$f" "$S/tnos-src/$l.tmp"
        mv "$S/tnos-src/$l.tmp" "$S/tnos-src/$l"
      fi
    done
  fi
  if [ "$v" = 2.10 ]; then
    mkdir "$S/tnos-doc"
    tar xzf "$ROOT/downloads/ia-tnos/Tnos-2.10-doc.tgz" -C "$S/tnos-doc"
    tar xzf "$ROOT/downloads/ia-tnos/Tnos-2.10-man.tgz" -C "$S"
  fi
  export GIT_INDEX_FILE=$PWD/.git/idx.tmp
  rm -f "$GIT_INDEX_FILE"
  git --work-tree="$S" add -A .
  T=$(git write-tree)
  unset GIT_INDEX_FILE
  printf 'TNOS %s release\n\nImported from the release archive %s (%s), as preserved in the\nInternet Archive item tnos-historical-source-code. %s\n' "$v" "$src" "$d" "$note" > .git/msg.tmp
  export GIT_AUTHOR_NAME="$WHO" GIT_AUTHOR_EMAIL="$MAIL" GIT_AUTHOR_DATE="${d}T12:00:00Z"
  export GIT_COMMITTER_NAME="$WHO" GIT_COMMITTER_EMAIL="$MAIL" GIT_COMMITTER_DATE="${d}T12:00:00Z"
  if [ -n "$PARENT" ]; then
    C=$(git commit-tree "$T" -p "$PARENT" -F .git/msg.tmp)
  else
    C=$(git commit-tree "$T" -F .git/msg.tmp)
  fi
  unset GIT_AUTHOR_NAME GIT_AUTHOR_EMAIL GIT_AUTHOR_DATE GIT_COMMITTER_NAME GIT_COMMITTER_EMAIL GIT_COMMITTER_DATE
  tag=Release$(echo "$v" | tr . _)
  git tag "$tag" "$C"
  PARENT=$C
  echo "$v $C"
}

mk 1.00 1994-01-15 tnos100s.zip "The archive is an MS-DOS zip: file names are lowercased here to match later releases, and the contents keep their original CRLF line endings. $NODOC"
mk 1.10 1994-11-20 Tnos-1.10-src.tgz "$NODOC"
mk 1.11 1995-03-01 Tnos-1.11-src.tgz "$NODOC"
mk 1.12 1995-03-30 Tnos-1.12-src.tgz "$NODOC"
mk 1.13 1995-05-12 Tnos-1.13-src.tgz "$NODOC"
mk 1.14 1995-06-16 Tnos-1.14-src.tgz "$NODOC"
mk 2.00 1995-07-03 Tnos-2.00-src.tgz "$NODOC"
mk 2.01 1995-09-23 Tnos-2.01-src.tgz "$NODOC"
mk 2.02 1995-11-25 Tnos-2.02-src.tgz "$NODOC"
mk 2.10 1996-07-23 Tnos-2.10-src.tgz "Documentation and manual pages come from Tnos-2.10-doc.tgz and Tnos-2.10-man.tgz in the same item."
mk 2.20 1996-10-05 Tnos-2.20-src.tar.gz "$NODOC"
mk 2.21 1997-02-08 Tnos-2.21-src.tar.gz "$NODOC"
mk 2.22 1997-06-29 Tnos-2.22-src.tar.gz "$NODOC"
mk 2.30 1997-09-14 Tnos-2.30-src.tar.gz "$NODOC"
rm -f .git/idx.tmp .git/msg.tmp

git replace --graft "$OLD240" "$PARENT"
FILTER_BRANCH_SQUELCH_WARNING=1 git filter-branch -- --all > /dev/null 2>&1
git replace -d "$OLD240" > /dev/null
git for-each-ref refs/original --format='%(refname)' | xargs -n1 git update-ref -d
git reset -q --hard master
