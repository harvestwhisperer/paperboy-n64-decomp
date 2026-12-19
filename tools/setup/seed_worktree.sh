#!/bin/sh
# Make a fresh worktree of the main checkout's commit buildable without a cold build: link the inputs
# (worktree.sh) and copy asm/, assets/ and build/{us,pal} from the main checkout, whose build must be
# up to date with that commit. Run from the worktree's root, before editing anything.
set -e
main=$(cd "$(git rev-parse --git-common-dir)/.." && pwd)
[ "$main" = "$(pwd)" ] && { echo "run this in a worktree, not the main checkout"; exit 1; }
[ -e build ] && { echo "build/ exists: this worktree is not fresh"; exit 1; }
[ -z "$(git status --porcelain)" ] || { echo "the worktree has changes"; exit 1; }
[ "$(git rev-parse HEAD)" = "$(git -C "$main" rev-parse HEAD)" ] || { echo "not the main checkout's commit"; exit 1; }
git ls-files -z | xargs -0 touch -h -d '2000-01-01'  # older than every copied product
sh tools/setup/worktree.sh
mkdir build
cp -a "$main/asm" "$main/assets" .
cp -a "$main/build/us" "$main/build/pal" build/
for v in us pal; do cp -a "$main"/config/$v/undefined_*_auto.txt config/$v/; done
for v in us pal; do make -s VERSION=$v; done
