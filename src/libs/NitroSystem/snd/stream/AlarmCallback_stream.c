/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 StrmCallback_stream();

void AlarmCallback_stream(s32 p0) {
    StrmCallback_stream(p0, 1);
}

#pragma thumb reset
