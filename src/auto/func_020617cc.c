/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02062594();
s32 func_020681b0();

s32 func_020617cc(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 != 0) {
        s32 t1 = ((u32)(*(u8 *)(t0 + 0xce) << 0x1f) >> 0x1f);
        if (t1 == 0) {
            return 0;
        }
        s32 t2 = func_02062594(t0, t1);
        if (t2 == 0) {
            return 0;
        }
    }
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1f) >> 0x1f) != 0) {
        if (*(u16 *)((u8 *)p0 + 0xcc) != 0) {
            s32 t3 = *(u32 *)((u8 *)p0 + 0xd8);
            if (t3 != 0) {
                if (*(u16 *)(t3 + 0x4e) == 0) {
                    return 0;
                }
            }
            func_020681b0(((u8 *)p0 + 0x11c), t3, *(u32 *)((u8 *)p0 + 0x154));
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
