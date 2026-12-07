/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5040();
void func_020c2074();
void func_020c211c();
void func_020c2174();
void func_020c22d4();

void func_020c2798(u8 *p0) {
    func_020d5040(0, p0, 0x48);
    *(u32 *)((u8 *)p0 + 0x10) = 1;
    *(u32 *)((u8 *)p0 + 0x14) = 3;
    *(u32 *)((u8 *)p0 + 0x18) = (u32)func_020c2074;
    *(u32 *)((u8 *)p0 + 0x1c) = (u32)func_020c211c;
    *(u32 *)((u8 *)p0 + 0x20) = (u32)func_020c2174;
    *(u32 *)((u8 *)p0 + 0x24) = (u32)func_020c22d4;
}

#pragma thumb reset
