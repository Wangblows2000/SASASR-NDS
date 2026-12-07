/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211ecf0[];
extern u8 data_0211ed74[];

void func_02079100(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_0211ecf0 + 0x68);
    s32 t1 = *(u32 *)((u8 *)data_0211ecf0 + 0x6c);
    s32 t2 = (*(u32 *)((u8 *)data_0211ecf0 + 0x68) + 0x1);
    if (t2 != t1) {
        if (t0 != (t1 + 0x3)) {
            *(u32 *)((u8 *)data_0211ed74 + (t0 << 2)) = p0;
            *(u32 *)((u8 *)data_0211ecf0 + 0x68) = t2;
            if (t2 >= 4) {
                *(u32 *)((u8 *)data_0211ecf0 + 0x68) = 0;
            }
        }
    }
}

#pragma thumb reset
