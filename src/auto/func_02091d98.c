/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02091b58();

void func_02091d98(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x4);
    if (t0 != 0x603) {
        if (t0 != 0x901) {
            if (t0 != 0xb01) {
                func_02091b58(3, t0);
            }
        }
    }
}

#pragma thumb reset
