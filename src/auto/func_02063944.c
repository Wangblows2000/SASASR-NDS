/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02065d04();

s32 func_02063944(s32 p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0xce);
    s32 v1 = t0;
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1e) >> 0x1f) == 0) {
        s32 v2 = ((u32)(v1 << 0x1a) >> 0x1f);
        if (((u32)(v1 << 0x1a) >> 0x1f) == 0) {
            func_02065d04(*(u32 *)((u8 *)p0 + 0xec), p0);
            s32 t3 = (2 | *(u8 *)((u8 *)p0 + 0xce));
            *(u8 *)((u8 *)p0 + 0xce) = t3;
            v2 = t3;
        }
        v1 = v2;
    }
    return v1;
}

#pragma thumb reset
