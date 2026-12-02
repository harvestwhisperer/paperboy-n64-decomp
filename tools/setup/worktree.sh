#!/bin/sh
# Make a git worktree of this repo buildable: link the untracked inputs (ROMs, SN kits, the
# ultralib checkout with its built archive) from the main checkout. Run from the worktree's root.
# Never commit the links: the `ultralib` link shows as a type change of the submodule.
set -e
main=$(cd "$(git rev-parse --git-common-dir)/.." && pwd)
here=$(pwd)
[ "$main" = "$here" ] && { echo "run this in a worktree, not the main checkout"; exit 1; }
for f in baserom.z64 baserom.pal.z64 tools/sn tools/wibo external lib/libmus/src lib/n_audio/src; do
    [ -e "$main/$f" ] && ln -sfn "$main/$f" "$f"
done
if [ ! -L ultralib ]; then
    rmdir ultralib 2>/dev/null || rm -rf ultralib
    ln -s "$main/ultralib" ultralib
fi
git update-index --assume-unchanged ultralib 2>/dev/null || true
echo "linked inputs from $main; now: make all-versions"
