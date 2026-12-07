/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114ee0[];
extern u8 data_02114f14[];
extern u8 data_021077f0[];
s32 func_0203b000();

void func_02036624(u8 *p0) {
    if ((*(u32 *)data_02114ee0 & 1) == 0) {
        s32 t0 = func_0203b000(data_02114f14, data_021077f0);
        *(u32 *)data_02114f14 = t0;
        *(u32 *)data_02114ee0 = (*(u32 *)data_02114ee0 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_02114f14;
}

#pragma thumb reset
