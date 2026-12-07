/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121e1c[];

void func_020bebc4(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    *(u8 *)((u8 *)t0 + 0x455) = 0;
    s32 t1 = *(u32 *)((u8 *)t0 + 0x824);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)data_02121e1c)(t1, *(u32 *)data_02121e1c);
    }
    *(u32 *)((u8 *)t0 + 0x824) = 0;
}

#pragma thumb reset
