/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114d68[];
extern u8 data_02114d64[];
extern u8 data_02104ab0[];
s32 func_0203b000();

void func_0201f40c(u8 *p0) {
    if ((*(u32 *)data_02114d68 & 1) == 0) {
        s32 t0 = func_0203b000(data_02114d64, data_02104ab0);
        *(u32 *)data_02114d64 = t0;
        *(u32 *)data_02114d68 = (*(u32 *)data_02114d68 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_02114d64;
}

#pragma thumb reset
