/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02040d80();
s32 func_02040a78();
s32 func_020405c8();
s32 func_02042840();

s32 func_02042fcc(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
    if (t0 != 0) {
        s32 t1 = func_02040d80(t0);
        if (t1 != 0) {
            func_02040a78(*(u32 *)((u8 *)p0 + 0x14));
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x20);
    if (t2 != 0) {
        s32 t3 = *(u32 *)((u8 *)t2 + 0x4);
        if (t3 != 0) {
            func_020405c8(t2, t3);
        }
    }
    s32 t4 = *(u32 *)((u8 *)p0 + 0x4);
    if (t4 != 0) {
        func_02042840(t4);
    }
    s32 t5 = *(u32 *)((u8 *)p0 + 0x28);
    if (t5 == 0) {
        return 1;
    }
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t5 + 0x10))(t5, *(u32 *)((u8 *)*(u32 *)t5 + 0x10));
    return 1;
}

#pragma thumb reset
