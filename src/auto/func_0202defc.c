/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114dac[];
extern u8 data_02114da0[];
extern u8 data_02106008[];
s32 func_0203b000();

void func_0202defc(u8 *p0) {
    if ((*(u32 *)data_02114dac & 1) == 0) {
        s32 t0 = func_0203b000(data_02114da0, data_02106008);
        *(u32 *)data_02114da0 = t0;
        *(u32 *)data_02114dac = (*(u32 *)data_02114dac | 1);
    }
    *(u32 *)p0 = *(u32 *)data_02114da0;
}

#pragma thumb reset
