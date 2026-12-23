/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 DWCi_GetMathRand32();

s32 DWCi_GetNewGroupId(void) {
    s32 t0 = DWCi_GetMatchCnt();
    s32 t1 = DWCi_GetMathRand32(0x989680);
    return ((*(u32 *)((u8 *)t0 + 0x678) + t1) + 0x5f5e100);
}

#pragma thumb reset
