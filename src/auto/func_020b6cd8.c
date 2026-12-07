/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b5b84();
s32 func_020b5690();
s32 func_020d6d60();

void func_020b6cd8(u8 *p0) {
    s32 t0 = func_020b5b84();
    if (*(u16 *)p0 == 0x12) {
        *(u16 *)((u8 *)t0 + 0x24) = *(u16 *)((u8 *)p0 + 0x2);
        s32 t1 = *(u16 *)((u8 *)p0 + 0x2);
        if (t1 == 0) {
            func_020b5690(t1);
        }
        func_020d6d60((t0 + 0x4));
    }
}

#pragma thumb reset
