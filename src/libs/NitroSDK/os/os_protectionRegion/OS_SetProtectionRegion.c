/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 OS_SetProtectionRegionParam();

void OS_SetProtectionRegion(s32 p0, s32 p1, s32 p2) {
    OS_SetProtectionRegionParam(p0, (((s32)p2 | ((s32)p1 & (-0x1000 << ((u32)(s32)((u8 *)p2 + -0x16) >> 1)))) | 1), p2);
}
