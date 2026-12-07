/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212967c[];

void func_020d5028(void) {
    *(u32 *)data_0212967c = 0;
    u32 t0 = *(u32 *)((u8 *)data_0212967c + 0x14);
    u32 t1 = *(u32 *)((u8 *)data_0212967c + 0x10);
    if (t1 != 0) {
        ((s32 (*)())t1)(t0, t1);
    }
}

#pragma thumb reset
