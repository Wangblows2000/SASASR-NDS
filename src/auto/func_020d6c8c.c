/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02129708[];
s32 func_020d6c48();
s32 func_020d6f78();
s32 func_020d7304();
s32 func_020d6ce4();
s32 func_020d68f0();
s32 func_020d6984();
s32 func_020d6d60();
s32 func_020d6f9c();
s32 func_020d8410();
s32 func_020d6ddc();

void func_020d6c8c(u8 *p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)data_02129708 + 0x20);
    if (t1 == (s32)p0) {
        func_020d6c48(t1);
    }
    func_020d6f78();
    func_020d7304(p0);
    func_020d6ce4(p0);
    s32 t2 = *(u32 *)((u8 *)p0 + 0x78);
    if (t2 != 0) {
        func_020d68f0(t2, p0);
    }
    func_020d6984(p0);
    *(u32 *)((u8 *)p0 + 0x64) = 2;
    func_020d6d60(((u8 *)p0 + 0x9c));
    func_020d6f9c();
    func_020d8410(t0);
    func_020d6ddc();
}

#pragma thumb reset
