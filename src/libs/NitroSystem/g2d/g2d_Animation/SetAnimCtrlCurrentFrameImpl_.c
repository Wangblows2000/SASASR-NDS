/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SetAnimCtrlCurrentFrameImpl_(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1c);
    if ((u32)(s32)p1 < (u32)*(u16 *)*(u32 *)((u8 *)p0 + 0x1c)) {
        s32 t1 = (*(u32 *)((u8 *)t0 + 0xc) + ((s32)p1 << 3));
        *(u32 *)p0 = t1;
        if (*(u16 *)((u8 *)t1 + 0x4) != 0) {
            *(u32 *)((u8 *)p0 + 0x4) = t1;
        }
        return 1;
    }
    return 0;
}

#pragma thumb reset
