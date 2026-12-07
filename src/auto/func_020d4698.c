/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02129664[];
s32 func_020d4708();
void func_020d45d0();
s32 func_020d6b04();
s32 func_020d6da8();
s32 func_020d8410();

void func_020d4698(s32 p0, s32 p1) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)data_02129664;
    if (t1 == 0) {
        *(u32 *)data_02129664 = p0;
        func_020d4708(((u8 *)p0 + 0xc4), t1);
        *(u32 *)((u8 *)p0 + 0xc0) = 0;
        func_020d6b04(p0, (u32)func_020d45d0, p0, ((s32)((u8 *)p0 + 0xe4) + ((s32)((u8 *)p1 + -0xe4) & ~3)), ((s32)((u8 *)p1 + -0xe4) & ~3), 0);
        func_020d6da8(p0);
    }
    func_020d8410(t0);
}

#pragma thumb reset
