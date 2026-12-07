/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_0212c4cc[];
s32 func_020e059c();
extern u8 data_0212c4d0[];
void func_020e05a8();
extern u8 data_0212c8f4[];
s32 func_020d6b04();
s32 func_020d6da8();
s32 func_020d8410();

void func_020e0538(s32 p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)data_0212c4cc;
    if (t1 == 0) {
        *(u32 *)data_0212c4cc = p0;
        func_020e059c(((u8 *)p0 + 0xc4), t1);
        func_020e059c(data_0212c4d0);
        *(u32 *)((u8 *)p0 + 0xc0) = 0;
        func_020d6b04(p0, (u32)func_020e05a8, p0, data_0212c8f4, 0x400, 0x14);
        func_020d6da8(p0);
    }
    func_020d8410(t0);
}

#pragma thumb reset
