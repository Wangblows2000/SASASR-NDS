/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020d8410();
extern u8 data_02129a58[];
s32 func_020d7e5c();

void func_020d8054(u8 *p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)p0;
    if (t1 == 0) {
        func_020d8410(t0, t1);
        return;
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
    if (t2 == 0) {
        *(u32 *)((u8 *)data_02129a58 + 0x8) = *(u32 *)((u8 *)p0 + 0x14);
    } else {
        *(u32 *)((u8 *)t2 + 0x14) = *(u32 *)((u8 *)p0 + 0x14);
    }
    s32 t3 = *(u32 *)((u8 *)p0 + 0x14);
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0x18) = t2;
    } else {
        *(u32 *)((u8 *)data_02129a58 + 0x4) = t2;
        if (t2 != 0) {
            func_020d7e5c(t2, data_02129a58);
        }
    }
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x1c) = 0;
    *(u32 *)((u8 *)p0 + 0x20) = 0;
    func_020d8410(t0);
}

#pragma thumb reset
