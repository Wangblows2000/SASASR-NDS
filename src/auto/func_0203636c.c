/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114d70[];
extern u8 data_02114d6c[];
extern u8 data_02104aa8[];
s32 func_0203b000();

void func_0203636c(u8 *p0) {
    if ((*(u32 *)data_02114d70 & 1) == 0) {
        s32 t0 = func_0203b000(data_02114d6c, data_02104aa8);
        *(u32 *)data_02114d6c = t0;
        *(u32 *)data_02114d70 = (*(u32 *)data_02114d70 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_02114d6c;
}

#pragma thumb reset
