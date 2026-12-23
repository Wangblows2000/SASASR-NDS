/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G2S_GetBG0ScrPtr();
extern u8 GXi_DmaId[];
s32 MIi_DmaCopy16();
s32 MIi_CpuCopy16();

void GXS_LoadBG0Scr(s32 p0, s32 p1, s32 p2) {
    s32 t0 = G2S_GetBG0ScrPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            MIi_DmaCopy16(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy16(p0, (t0 + (s32)p1), p2);
}

#pragma thumb reset
