/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_0211ecf0[];
extern u8 data_0211ed74[];
s32 func_020d8410();

s32 func_020790c8(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)data_0211ecf0 + 0x6c);
    s32 v2;
    if (*(u32 *)((u8 *)data_0211ecf0 + 0x68) == t1) {
        v2 = 0;
    } else {
        s32 t3 = *(u32 *)((u8 *)data_0211ed74 + (t1 << 2));
        *(u32 *)((u8 *)data_0211ecf0 + 0x6c) = (t1 + 0x1);
        if ((t1 + 0x1) >= 4) {
            *(u32 *)((u8 *)data_0211ecf0 + 0x6c) = 0;
        }
        v2 = t3;
    }
    func_020d8410(t0);
    return v2;
}

#pragma thumb reset
