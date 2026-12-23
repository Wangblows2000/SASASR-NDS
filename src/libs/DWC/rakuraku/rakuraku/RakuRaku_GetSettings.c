/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRakuRakuSettings[];
s32 memcpy();

s32 RakuRaku_GetSettings(s32 p0) {
    memcpy(p0, sRakuRakuSettings, 0xe8);
    return 1;
}

#pragma thumb reset
