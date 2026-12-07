/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129708[];
s32 func_020d6c20();
s32 func_020d6fc8();
s32 func_020d7080();

void func_020d6be4(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)data_02129708 + 0x14);
    if (t0 != 0) {
        func_020d6fc8(p0, (u32)func_020d6c20, t0);
        s32 t1 = *(u32 *)p0;
        *(u32 *)p0 = (0x80 | *(u32 *)p0);
        *(u32 *)((u8 *)p0 + 0x64) = 1;
        *(u32 *)((u8 *)p0 + 0x4) = p1;
        func_020d7080(p0, t1);
        return;
    }
    func_020d6c20(p1);
}

#pragma thumb reset
