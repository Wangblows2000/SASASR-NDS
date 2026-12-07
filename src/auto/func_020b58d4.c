/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b5490();

s32 func_020b58d4(void) {
    s32 t0 = func_020b5490();
    s32 t1 = *(u32 *)((u8 *)t0 + 0x12c4);
    if (t1 != 0) {
        if ((u32)*(u32 *)((u8 *)t0 + 0x12c8) > (u32)0xc) {
            return *(u32 *)((u8 *)t1 + 0x4);
        }
    }
    return 0;
}

#pragma thumb reset
