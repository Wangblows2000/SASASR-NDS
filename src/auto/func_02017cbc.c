/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021149cc[];
extern u8 data_021149e4[];
extern u8 data_021043e8[];
s32 func_0203b000();

void func_02017cbc(u8 *p0) {
    if ((*(u32 *)data_021149cc & 1) == 0) {
        s32 t0 = func_0203b000(data_021149e4, data_021043e8);
        *(u32 *)data_021149e4 = t0;
        *(u32 *)data_021149cc = (*(u32 *)data_021149cc | 1);
    }
    *(u32 *)p0 = *(u32 *)data_021149e4;
}

#pragma thumb reset
