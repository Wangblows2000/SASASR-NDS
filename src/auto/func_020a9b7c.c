/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020a9ae8();
void func_020a9ad4();
void func_020a9ae0();
s32 func_0209b0ec();

s32 func_020a9b7c(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    *(u32 *)((u8 *)t0 + 0x5d0) = 0;
    *(u32 *)((u8 *)t0 + 0x5cc) = 0;
    s32 t1 = func_0209b0ec(0x20, 4, (u32)func_020a9ad4, (u32)func_020a9ae0, (u32)func_020a9ae8);
    *(u32 *)((u8 *)t0 + 0x5c8) = t1;
    s32 v2 = 0;
    if (*(u32 *)((u8 *)t0 + 0x5c8) != 0) {
        v2 = 1;
    }
    return v2;
}

#pragma thumb reset
