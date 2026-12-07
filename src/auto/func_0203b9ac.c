/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115170[];
extern u8 data_0211516c[];
extern u8 data_02107d30[];
s32 func_0203b000();

void func_0203b9ac(u8 *p0) {
    if ((*(u32 *)data_02115170 & 1) == 0) {
        s32 t0 = func_0203b000(data_0211516c, data_02107d30);
        *(u32 *)data_0211516c = t0;
        *(u32 *)data_02115170 = (*(u32 *)data_02115170 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_0211516c;
}

#pragma thumb reset
