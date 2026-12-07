/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fe5b8[];

s32 func_02011638(s32 p0) {
    return *(s16 *)((u8 *)data_020fe5b8 + (((s32)(s32)p0 >> 4) << 2));
}

#pragma thumb reset
