/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2SendAck();

s32 gti2CheckPendingAck(s32 p0, s32 p1) {
    if (*(u32 *)((u8 *)p0 + 0x90) == 0) {
        return 1;
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0x94);
    s32 t1 = ((s32)p1 - *(u32 *)((u8 *)p0 + 0x94));
    if ((u32)t1 > (u32)0x64) {
        s32 t2 = gti2SendAck(p0, t1, t0);
        if (t2 == 0) {
            return 0;
        }
    }
    return 1;
}

#pragma thumb reset
