/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NetLink_CallMpStartCallback(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x318c);
    if (t0 != 0) {
        ((s32 (*)())t0)(p1, p1, t0);
    }
}

#pragma thumb reset
