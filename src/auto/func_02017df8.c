/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021149e8[];
extern u8 data_021149f4[];
extern u8 data_0210449c[];
s32 func_0203b000();

void func_02017df8(u8 *p0) {
    if ((*(u32 *)data_021149e8 & 1) == 0) {
        s32 t0 = func_0203b000(data_021149f4, data_0210449c);
        *(u32 *)data_021149f4 = t0;
        *(u32 *)data_021149e8 = (*(u32 *)data_021149e8 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_021149f4;
}

#pragma thumb reset
