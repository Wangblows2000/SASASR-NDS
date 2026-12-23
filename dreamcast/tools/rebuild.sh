#!/bin/bash
# Quick developer loop: compile what changed and renew the disc image.
cd "$(dirname "$0")/../.." && . dreamcast/env.sh
python3 dreamcast/tools/gen_build.py >/dev/null
ninja -f build/dc/build.ninja -j4 > build/dc/ninja.log 2>&1 || { grep -E "error|undefined|multiple" build/dc/ninja.log | head -30; exit 1; }
python3 dreamcast/tools/make_disc.py 2>/dev/null
