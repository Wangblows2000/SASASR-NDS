/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114d74[];
extern u8 data_02114d78[];
extern u8 data_02104f40[];
s32 func_0203b000();

void func_0201f6f4(u8 *p0) {
    if ((*(u32 *)data_02114d74 & 1) == 0) {
        s32 t0 = func_0203b000(data_02114d78, data_02104f40);
        *(u32 *)data_02114d78 = t0;
        *(u32 *)data_02114d74 = (*(u32 *)data_02114d74 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_02114d78;
}

#pragma thumb reset
