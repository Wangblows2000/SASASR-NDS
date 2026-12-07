/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020da1ec();

void func_02037174(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x38) != 0) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x44);
        if (t0 != 0) {
            func_020da1ec(t0);
            *(u8 *)((u8 *)p0 + 0x44) = 0;
        }
        *(u32 *)((u8 *)p0 + 0x3c) = -1;
        *(u32 *)((u8 *)p0 + 0x40) = -1;
        *(u8 *)((u8 *)p0 + 0x4c) = 0;
        *(u8 *)((u8 *)p0 + 0x4c) = 0;
        *(u8 *)((u8 *)p0 + 0x38) = 0;
    }
}

#pragma thumb reset
