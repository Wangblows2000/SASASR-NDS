/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212028c[];

void func_0207f15c(u8 *p0, u8 *p1) {
    if ((s32)p0 != 0) {
        *(u32 *)p0 = *(u32 *)((u8 *)data_0212028c + 0x18);
    }
    if ((s32)p1 != 0) {
        *(u32 *)p1 = *(u32 *)((u8 *)data_0212028c + 0x1c);
    }
}

#pragma thumb reset
