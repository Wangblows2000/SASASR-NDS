/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02034698();
s32 func_020ea474();

s32 func_0203421c(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)p0 = 0;
    s32 t0 = func_020ea474(*(u32 *)((u8 *)p0 + 0x4), 0xc, 0, (u32)func_02034698, 0);
    *(u32 *)((u8 *)p0 + 0x8) = t0;
    return (s32)p0;
}

#pragma thumb reset
