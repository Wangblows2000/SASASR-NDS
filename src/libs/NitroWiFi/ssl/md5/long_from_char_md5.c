/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuCopy8();

void long_from_char_md5(s32 p0, s32 p1, s32 p2) {
    MI_CpuCopy8(p1, p0, p2);
}

#pragma thumb reset
