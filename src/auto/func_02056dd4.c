/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02057010();

s32 func_02056dd4(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_02057010(p1, ((s32)((u8 *)p0 + 0x8c) + ((*(u32 *)((u8 *)p0 + 0x84) - 0x1) << 7)));
    if (t0 == 0) {
        s32 t1 = func_02057010(p2, ((u8 *)p0 + 0x6bc));
        if (t1 == 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
