/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sAossDriver[];

s32 AOSS_CallProgressCallback(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sAossDriver + 0x4);
    if (t0 != 0) {
        ((s32 (*)())t0)(p0, t0);
    }
    return 0;
}

#pragma thumb reset
