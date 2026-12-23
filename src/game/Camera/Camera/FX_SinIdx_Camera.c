/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 FX_SinCosTable_[];

s32 FX_SinIdx_Camera(s32 p0) {
    return *(s16 *)((u8 *)FX_SinCosTable_ + (((s32)(s32)p0 >> 4) << 2));
}

#pragma thumb reset
