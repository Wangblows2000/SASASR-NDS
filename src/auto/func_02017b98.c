/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021149c4[];
extern u8 data_021149c8[];
extern u8 data_02104398[];
s32 func_0203b000();

void func_02017b98(u8 *p0) {
    if ((*(u32 *)data_021149c4 & 1) == 0) {
        s32 t0 = func_0203b000(data_021149c8, data_02104398);
        *(u32 *)data_021149c8 = t0;
        *(u32 *)data_021149c4 = (*(u32 *)data_021149c4 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_021149c8;
}

#pragma thumb reset
