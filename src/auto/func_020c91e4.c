/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c7804();
void func_020c9250();
void func_020c92f4();
void func_020c9300();
void func_020c9328();
void func_020c9334();
void func_020c9354();
void func_020c9358();
void func_020c936c();

void func_020c91e4(s32 p0, s32 p1) {
    s32 t0 = func_020c7804(p1);
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x16c) = (u32)func_020c9250;
        *(u32 *)((u8 *)p0 + 0x170) = (u32)func_020c92f4;
        *(u32 *)((u8 *)p0 + 0x174) = (u32)func_020c9300;
        *(u32 *)((u8 *)p0 + 0x178) = (u32)func_020c9328;
        return;
    }
    *(u32 *)((u8 *)p0 + 0x16c) = (u32)func_020c9334;
    *(u32 *)((u8 *)p0 + 0x170) = (u32)func_020c9354;
    *(u32 *)((u8 *)p0 + 0x174) = (u32)func_020c9358;
    *(u32 *)((u8 *)p0 + 0x178) = (u32)func_020c936c;
}

#pragma thumb reset
