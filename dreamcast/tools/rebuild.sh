#!/bin/bash
# Quick developer loop: compile what changed and renew the disc image.
# DC_TEST=1 adds dreamcast/test/race_test.c, DC_SAN=1 run-time checks, DC_BUILD=DIR another build directory.
cd "$(dirname "$0")/../.." && . dreamcast/env.sh
python3 dreamcast/tools/gen_build.py >/dev/null
B=${DC_BUILD:-build/dc}
ninja -f $B/build.ninja -j${JOBS:-4} > $B/ninja.log 2>&1 || { grep -E "error|undefined|multiple" $B/ninja.log | head -30; exit 1; }
T=dreamcast/tools
S=build/dc/ui.stamp
if [ $T/patch_ui.py -nt $S ] || [ $T/ui_text.json -nt $S ] || [ $T/patch_scripts.py -nt $S ]; then
    python3 $T/patch_ui.py | tail -1 && python3 $T/patch_scripts.py && touch $S || exit 1
fi
python3 dreamcast/tools/make_disc.py 2>/dev/null
