#!/bin/bash
# Builds ~/tnos-recovery/cbs from cbs1.00.tgz (ibiblio, pub/linux/apps/ham).
set -e
cd "$(dirname "$0")"
ROOT=$PWD
rm -rf cbs
git init -q -b master cbs
cd cbs
git config core.autocrlf false
tar xzf "$ROOT/downloads/cbs/cbs1.00.tgz"
git add -A .
cat > "$ROOT/.cbsmsg" <<'EOF'
CBS 1.00 release

CallBook Server, an Amateur Radio call book server built from the FCC's
licence data. Imported from the release archive cbs1.00.tgz (1995-06-16),
as mirrored at ibiblio.org/pub/linux/apps/ham. The archive ships Linux
a.out executables next to the source, and they are kept here as released.
EOF
GIT_AUTHOR_NAME="Brian Lantz" GIT_AUTHOR_EMAIL="blantz@users.sourceforge.net" GIT_AUTHOR_DATE="1995-06-16T21:01:00Z" \
GIT_COMMITTER_NAME="Brian Lantz" GIT_COMMITTER_EMAIL="blantz@users.sourceforge.net" GIT_COMMITTER_DATE="1995-06-16T21:01:00Z" \
git commit -q -F "$ROOT/.cbsmsg"
rm -f "$ROOT/.cbsmsg"
git tag Release1_00
