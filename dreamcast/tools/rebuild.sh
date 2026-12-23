#!/bin/bash
# Quick developer loop: compile what changed and renew the disc image.
cd "$(dirname "$0")/../.." && . dreamcast/env.sh
python3 dreamcast/tools/gen_build.py >/dev/null
ninja -f build/dc/build.ninja -j4 > build/dc/ninja.log 2>&1 || { grep -E "error|undefined|multiple" build/dc/ninja.log | head -30; exit 1; }
T=dreamcast/tools
if [ $T/patch_ui.py -nt build/dc/ui.stamp ] || [ $T/ui_text.json -nt build/dc/ui.stamp ] || [ $T/patch_scripts.py -nt build/dc/ui.stamp ]; then
    python3 $T/patch_ui.py | tail -1 && python3 $T/patch_scripts.py && touch build/dc/ui.stamp || exit 1
fi
python3 dreamcast/tools/make_disc.py 2>/dev/null
