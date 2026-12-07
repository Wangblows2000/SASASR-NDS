/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021204fc[];

s32 func_02091ad0(s32 p0) {
    return ((s32)data_021204fc + ((s32)p0 << 3));
}

#pragma thumb reset
