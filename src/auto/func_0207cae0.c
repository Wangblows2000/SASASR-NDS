/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210d7c0[];
s32 func_0207c7b0();
s32 func_0208c4dc();
extern u8 data_02120274[];
s32 func_020d5104();
s32 func_0208c580();
void func_0207cb48();
s32 func_0208e360();

void func_0207cae0(s32 p0) {
    s32 t0 = func_0207c7b0(*(u32 *)((u8 *)data_0210d7c0 + ((s32)p0 << 2)), ((s32)p0 << 2));
    s32 t1 = func_0208c4dc(t0, 0, 4);
    func_020d5104(t1, *(u32 *)data_02120274, 0xc0);
    func_0208c580(t1);
    func_0208e360(1, (u32)func_0207cb48, 0, 0x78);
}

#pragma thumb reset
