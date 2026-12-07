/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020436c4();
s32 func_020380d0();
extern u8 data_02117630[];

s32 func_020407b0(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x2c);
    if (t0 != 0) {
        func_020436c4(*(u32 *)((u8 *)p0 + 0x34), t0);
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x30);
    if (t1 != 0) {
        if (t1 != 0) {
            func_020380d0(3, t1);
            *(u32 *)((u8 *)p0 + 0x30) = 0;
        }
    }
    if ((s32)p0 == *(u32 *)data_02117630) {
        *(u32 *)data_02117630 = 0;
    }
    return (s32)p0;
}

#pragma thumb reset
