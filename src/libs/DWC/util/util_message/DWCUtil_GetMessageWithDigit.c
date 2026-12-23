/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtil_GetMessageWithDigit(u8 *p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x4) + *(u32 *)((u8 *)*(u32 *)p0 + ((u32)((s32)p1 << 0x10) >> 0xe)));
    if ((s32)p2 >= 0) {
        *(u16 *)((u8 *)t0 + ((s32)p2 << 1)) = (u32)((u8 *)p3 + 0x30);
    }
    return t0;
}

#pragma thumb reset
