/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 kBGExtPlttCntOffset_g2d_Screen[];

s32 GetBGExtPlttSlot(s32 p0) {
    s32 t0 = *(u16 *)((u8 *)kBGExtPlttCntOffset_g2d_Screen + ((s32)p0 << 1));
    s32 v1 = (s32)p0;
    if (t0 != 0) {
        s32 v2 = v1;
        if ((((u32)0x4000000 >> 0xd) & *(u16 *)((u8 *)t0 + 0x4000000)) != 0) {
            v2 = (v2 + 0x2);
        }
        v1 = v2;
    }
    return v1;
}

#pragma thumb reset
