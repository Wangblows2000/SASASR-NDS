/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SBReleaseStr();

void KeyValFree(u8 *p0) {
    SBReleaseStr(0, *(u32 *)p0);
    SBReleaseStr(0, *(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset
