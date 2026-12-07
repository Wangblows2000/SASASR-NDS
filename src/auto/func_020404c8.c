/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020436c4();
s32 func_020d8410();

void func_020404c8(u8 *p0, u8 *p1) {
    s32 t0 = func_020d83fc();
    u32 t1 = *(u32 *)((u8 *)p1 + 0x4);
    u32 t2 = *(u32 *)p1;
    if (t1 != 0) {
        *(u32 *)t1 = t2;
    } else {
        *(u32 *)p0 = t2;
    }
    u32 t3 = *(u32 *)p1;
    u32 t4 = *(u32 *)((u8 *)p1 + 0x4);
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0x4) = t4;
    } else {
        *(u32 *)((u8 *)p0 + 0x4) = t4;
    }
    *(u32 *)p1 = 0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    u32 t5 = *(u32 *)((u8 *)p0 + 0x8);
    func_020436c4(t5, p1);
    func_020d8410(t0);
}

#pragma thumb reset
