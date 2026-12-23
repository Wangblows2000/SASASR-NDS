#!/bin/bash
# Build the Dreamcast disc image from the sources and the user's extracted ROM.
#   dreamcast/build.sh [jobs]
# Result: build/dc/gdi/sasr.gdi. Later runs only redo what changed.
set -e
cd "$(dirname "$0")/.."
. dreamcast/env.sh
J=${1:-$(nproc)}
[ -d extract/eur/files ] || { echo "extract/eur is missing: extract your ROM first (docs/building.md)"; exit 1; }
python3 dreamcast/tools/gen_build.py
ninja -f build/dc/build.ninja -j "$J"
python3 dreamcast/tools/make_tree.py
python3 dreamcast/tools/patch_ui.py | tail -1
python3 dreamcast/tools/patch_scripts.py
[ -f build/dc/disc/data/Movie/DSintro.dcm ] || python3 dreamcast/tools/convert_movie.py
[ -f build/dc/music.json ] || python3 dreamcast/tools/convert_audio.py
python3 dreamcast/tools/make_disc.py
