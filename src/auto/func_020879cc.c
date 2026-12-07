/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120344[];
void func_02087954();
s32 func_0207f11c();

void func_020879cc(void) {
    s32 t0 = (*(u8 *)data_02120344 + 0x1);
    *(u8 *)data_02120344 = t0;
    if ((u32)*(u8 *)data_02120344 >= (u32)0x78) {
        func_0207f11c((u32)func_02087954, t0);
    }
}

#pragma thumb reset
