#!/bin/bash
# Make a second working copy with its own build directory, so several people can work side by side.
#   worktree.sh DIR BRANCH      new branch BRANCH from the current commit, checked out in DIR
# The extracted ROM is linked, the build results are copied, so the first build there is short.
set -e
cd "$(dirname "$0")/../.."
SRC=$PWD
DIR=$(realpath -m "$1")
[ -e "$DIR" ] && { echo "$DIR exists already"; exit 1; }
git worktree add -q -b "$2" "$DIR"
cd "$DIR"
for f in "$SRC"/extract/*; do
    [ -e "extract/$(basename "$f")" ] || ln -s "$f" extract/
done
mkdir -p build
cp -a "$SRC/build/dc" build/dc
# Older than every copied object, so ninja does not compile everything again.
git ls-files -z | xargs -0 touch -h -r "$SRC/build/dc/IP.BIN" -d "-1 day"
echo "$DIR"
