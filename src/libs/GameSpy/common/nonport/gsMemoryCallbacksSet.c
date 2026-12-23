/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sStatics_nonport[];

void gsMemoryCallbacksSet(s32 p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)((u8 *)sStatics_nonport + 0x8) = p0;
    *(u32 *)((u8 *)sStatics_nonport + 0xc) = p1;
    *(u32 *)((u8 *)sStatics_nonport + 0x10) = p2;
    *(u32 *)((u8 *)sStatics_nonport + 0x14) = p3;
}

#pragma thumb reset
