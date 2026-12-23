#!/bin/bash
# Checks tnos-full: each release tag's tnos-src equals the unpacked archive,
# and every commit from 2.40 on has the same tree as in ./tnos.
cd "$(dirname "$0")"
ROOT=$PWD
V=/private/tmp/claude-501/s/114374397175/scratchpad/verify
for v in 1.10 1.11 1.12 1.13 1.14 2.00 2.01 2.02 2.10 2.20 2.21 2.22 2.30; do
  tag=Release$(echo "$v" | tr . _)
  rm -rf "$V"; mkdir -p "$V"
  git -C tnos-full archive "$tag" tnos-src | tar xf - -C "$V"
  n=$(diff -r "$V/tnos-src" "$ROOT/rel/$v" | wc -l)
  echo "$v differences: $n"
done
rm -rf "$V"; mkdir -p "$V"
git -C tnos-full archive Release1_00 tnos-src | tar xf - -C "$V"
bad=0
for f in "$ROOT"/rel/1.00/*; do
  l=$(basename "$f" | tr A-Z a-z)
  cmp -s "$f" "$V/tnos-src/$l" || bad=$((bad+1))
done
echo "1.00 differences: $bad (of $(ls "$ROOT/rel/1.00" | wc -l) files, $(ls "$V/tnos-src" | wc -l) in commit)"
rm -rf "$V"
git -C tnos log --format=%T Release2_40^..master > /tmp/trees.old 2>/dev/null || git -C tnos log --format=%T master > /tmp/trees.old
git -C tnos-full log --format=%T Release2_30..master > /tmp/trees.new
cmp /tmp/trees.old /tmp/trees.new && echo "2.40-to-2010 trees identical: $(wc -l < /tmp/trees.new) commits"
git -C tnos rev-parse 'import-1.1.1^{tree}' 'Release3_00^{tree}'
git -C tnos-full rev-parse 'import-1.1.1^{tree}' 'Release3_00^{tree}'
