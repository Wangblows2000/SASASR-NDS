/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad3ec();
s32 func_020aef28();

s32 func_020af0e4(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    s32 t1 = *(u32 *)p0;
    if (*(u32 *)((u8 *)*(u32 *)p0 + 0xc) != 7) {
        s32 t2 = func_020ad3ec(t1, t0);
        if (t2 == 0) {
            return 0;
        }
    }
    if (*(u32 *)((u8 *)t1 + 0xc) == 7) {
        if (*(u32 *)((u8 *)t1 + 0x14) == 0) {
            if (*(u32 *)((u8 *)t1 + 0x24) == 0) {
                func_020aef28(t1);
            }
        }
    }
    return 1;
}

#pragma thumb reset
