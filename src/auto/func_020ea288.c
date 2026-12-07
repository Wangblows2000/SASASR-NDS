/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020ea288(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
        if (t1 != 0) {
            ((s32 (*)())t1)(t0, -1, t1);
        }
    }
}

#pragma thumb reset
