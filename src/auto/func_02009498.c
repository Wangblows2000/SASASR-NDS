/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021034bc[];
s32 func_0203f118();
s32 func_02038344();

s32 func_02009498(u8 *p0) {
    *(u32 *)p0 = (u32)data_021034bc;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x24);
    if (t0 != 0) {
        if (t0 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x20);
    if (t1 != 0) {
        if (t1 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t2 != 0) {
        if (t2 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t2 + 0x4))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x4));
        }
    }
    s32 t3 = *(u32 *)((u8 *)p0 + 0x18);
    if (t3 != 0) {
        func_0203f118(t3);
    }
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
