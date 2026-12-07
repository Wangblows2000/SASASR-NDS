/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114ec8[];
extern u8 data_02114ecc[];
extern u8 data_02106d84[];
s32 func_0203b000();

void func_02032238(u8 *p0) {
    if ((*(u32 *)data_02114ec8 & 1) == 0) {
        s32 t0 = func_0203b000(data_02114ecc, data_02106d84);
        *(u32 *)data_02114ecc = t0;
        *(u32 *)data_02114ec8 = (*(u32 *)data_02114ec8 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_02114ecc;
}

#pragma thumb reset
