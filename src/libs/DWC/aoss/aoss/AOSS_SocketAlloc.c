/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sAossDriver[];

s32 AOSS_SocketAlloc(s32 p0, s32 p1) {
    if ((s32)p1 > 0) {
        s32 t0 = ((s32 (*)())*(u32 *)sAossDriver)(p1);
        return t0;
    }
    return 0;
}

#pragma thumb reset
