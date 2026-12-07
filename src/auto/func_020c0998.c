/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212413c[];
s32 func_020c0a90();
void func_020c09cc();
extern u8 data_021139a4[];
void func_020c0a8c();
extern u8 data_021139a8[];

void func_020c0998(s32 p0, s32 p1) {
    *(u32 *)((u8 *)data_0212413c + 0x8) = p0;
    func_020c0a90(p0, data_0212413c);
    if ((s32)p1 != 0) {
        *(u32 *)data_021139a4 = (u32)func_020c09cc;
        *(u32 *)data_021139a8 = (u32)func_020c0a8c;
    }
}

#pragma thumb reset
