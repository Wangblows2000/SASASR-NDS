/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02124164[];
s32 func_020c108c();
void func_020c0fd8();
extern u8 data_021139a4[];
void func_020c105c();
extern u8 data_021139a8[];

void func_020c0fa0(s32 p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)((u8 *)data_02124164 + 0x8) = p0;
    *(u32 *)((u8 *)data_02124164 + 0xc) = p1;
    *(u32 *)((u8 *)data_02124164 + 0x10) = p2;
    func_020c108c(p0, p1, p2, data_02124164);
    if ((s32)p3 != 0) {
        *(u32 *)data_021139a4 = (u32)func_020c0fd8;
        *(u32 *)data_021139a8 = (u32)func_020c105c;
    }
}

#pragma thumb reset
