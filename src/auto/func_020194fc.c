/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114cf0[];
extern u8 data_02114cf4[];
extern u8 data_021047c8[];
s32 func_0203b000();

void func_020194fc(u8 *p0) {
    if ((*(u32 *)data_02114cf0 & 1) == 0) {
        s32 t0 = func_0203b000(data_02114cf4, data_021047c8);
        *(u32 *)data_02114cf4 = t0;
        *(u32 *)data_02114cf0 = (*(u32 *)data_02114cf0 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_02114cf4;
}

#pragma thumb reset
