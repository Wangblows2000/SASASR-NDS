/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sStatics_nonport[];

void gsirealloc(s32 p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)sStatics_nonport + 0x10))(p0, p1, *(u32 *)((u8 *)sStatics_nonport + 0x10));
}

#pragma thumb reset
