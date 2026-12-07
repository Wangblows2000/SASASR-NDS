/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02111748[];
s32 func_0209c578();
s32 func_020af30c();
extern u8 data_0211176c[];

void func_020af3d8(u8 *p0) {
    if ((s32)p0 == 0) {
        func_0209c578(7, 0, 0x10, data_02111748);
        return;
    }
    s32 t0 = func_020af30c(*(u32 *)p0, *(u16 *)((u8 *)p0 + 0x4), 0);
    s32 t1 = func_020af30c(*(u32 *)((u8 *)p0 + 0x8), *(u16 *)((u8 *)p0 + 0xc), 0);
    func_0209c578(7, 0, 0x10, data_0211176c, t0, t1);
}

#pragma thumb reset
