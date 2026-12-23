/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sStatics_nonport[];

s32 CheckRcode(s32 p0, s32 p1) {
    s32 v0 = (s32)p0;
    if ((s32)p0 < 0) {
        *(u32 *)((u8 *)sStatics_nonport + 0x4) = v0;
        v0 = (s32)p1;
    }
    return v0;
}

#pragma thumb reset
