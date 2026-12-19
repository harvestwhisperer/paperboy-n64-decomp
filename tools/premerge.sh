#!/bin/sh
# usage: premerge.sh BRANCH "message"  -- merges, resolves the mechanical conflicts, lists the rest
cd "$(dirname "$0")/.."
git merge --no-ff "$1" -m "$2" >/dev/null 2>&1
U=$(git diff --name-only --diff-filter=U)
for f in $U; do
  case $f in
    atlas/symbols.csv|atlas/tus.csv|research/nonmatching/tiers.csv) python3 tools/merge_resolve.py csv $f >/dev/null && git add $f;;
    config/*/splat.*.yaml) python3 tools/merge_resolve.py yaml $f >/dev/null && git add $f;;
    config/*/const_syms.ld|config/*/symbol_addrs.txt) ;;
    Makefile|atlas/renames.csv|docs/compiler.md|docs/version_diffs.md) sed -i '/^<<<<<<< /d;/^=======$/d;/^>>>>>>> /d' $f && git add $f;;
    src/*/tu_*.h) python3 tools/merge_resolve.py header $f >/dev/null && git add $f;;
  esac
done
python3 tools/atlas/atlas.py gen >/dev/null && git add config/*/const_syms.ld config/*/symbol_addrs.txt 2>/dev/null
python3 tools/sect_split.py >/dev/null 2>&1
echo "UNRESOLVED:"; git diff --name-only --diff-filter=U
