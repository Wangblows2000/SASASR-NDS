/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sStatics_nonport[];

void gsifree(s32 p0) {
    if ((s32)p0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)sStatics_nonport + 0xc))(p0, *(u32 *)((u8 *)sStatics_nonport + 0xc));
    }
}

#pragma thumb reset
