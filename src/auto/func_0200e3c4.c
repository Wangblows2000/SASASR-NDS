/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02103d50[];
extern u8 data_02114610[];
extern u8 data_021145c4[];
s32 func_020051b0();
s32 func_0200ef00();
s32 func_02038344();

s32 func_0200e3c4(u8 *p0) {
    *(u32 *)p0 = (u32)data_02103d50;
    s32 t0 = *(u32 *)data_02114610;
    if (t0 != 0) {
        if (*(u8 *)((u8 *)p0 + 0x58) != 0) {
            if (t0 != 0) {
                func_020051b0(*(u32 *)data_021145c4, t0);
            }
            *(u32 *)data_02114610 = 0;
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x40);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    func_0200ef00(p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
