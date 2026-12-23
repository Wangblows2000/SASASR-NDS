/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Channel_AttachData(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x7c);
    if (t0 == 0) {
        return 9;
    }
    if (t0 != 1) {
        return 0xb;
    }
    if (*(u32 *)((u8 *)p1 + 0x34) == 0) {
        return 0x1d;
    }
    if (*(u32 *)((u8 *)p1 + 0x38) == 0) {
        return 0x1e;
    }
    *(u32 *)((u8 *)p0 + 0x34) = (u32)p1;
    return 0;
}

#pragma thumb reset
