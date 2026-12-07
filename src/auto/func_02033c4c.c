/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042fb8();
s32 func_0205e478();

void func_02033c4c(void) {
    s32 t0 = func_02042fb8(*(u32 *)data_027e018c);
    if (t0 != 3) {
        s32 t1 = func_0205e478();
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x60))(t1, 0x22);
    }
}

#pragma thumb reset
