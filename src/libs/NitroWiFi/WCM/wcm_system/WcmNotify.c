/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 wcmw[];
s32 WcmNotifyEx();

void WcmNotify(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = *(s16 *)((u8 *)*(u32 *)((u8 *)wcmw + 0x4) + 0x12da);
    *(u16 *)((u8 *)*(u32 *)((u8 *)wcmw + 0x4) + 0x12da) = 0;
    WcmNotifyEx(t0, p0, p1, p2, p3);
}

#pragma thumb reset
