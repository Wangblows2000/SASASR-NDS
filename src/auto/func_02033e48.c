/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114ed4[];
extern u8 data_02114edc[];
extern u8 data_02106efc[];
s32 func_0203b000();

void func_02033e48(u8 *p0) {
    if ((*(u32 *)data_02114ed4 & 1) == 0) {
        s32 t0 = func_0203b000(data_02114edc, data_02106efc);
        *(u32 *)data_02114edc = t0;
        *(u32 *)data_02114ed4 = (*(u32 *)data_02114ed4 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_02114edc;
}

#pragma thumb reset
