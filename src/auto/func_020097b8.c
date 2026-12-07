/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02103524[];
s32 func_0203f118();
s32 func_02038344();

s32 func_020097b8(u8 *p0) {
    *(u32 *)p0 = (u32)data_02103524;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x18);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x10);
    if (t2 != 0) {
        func_0203f118(t2);
    }
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
