/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G2S_GetBG1CharPtr();
extern u8 GXi_DmaId[];
s32 MIi_DmaCopy32();
s32 MIi_CpuCopy32();

void GXS_LoadBG1Char(s32 p0, s32 p1, s32 p2) {
    s32 t0 = G2S_GetBG1CharPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x30) {
            MIi_DmaCopy32(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy32(p0, (t0 + (s32)p1), p2);
}

#pragma thumb reset
