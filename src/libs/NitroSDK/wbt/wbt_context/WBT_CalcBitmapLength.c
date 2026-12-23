/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _s32_div_f();

s32 WBT_CalcBitmapLength(s32 p0, s32 p1) {
    s32 t0 = _s32_div_f((((s32)p1 + *(s16 *)((u8 *)p0 + 0x2f0)) - 0x1), *(s16 *)((u8 *)p0 + 0x2f0), *(s16 *)((u8 *)p0 + 0x2f0));
    return (((t0 + 0x1f) & ~0x1f) << 2);
}

#pragma thumb reset
