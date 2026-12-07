/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120320[];
void func_02085d90();
s32 func_0207f11c();

void func_02085e08(void) {
    s32 t0 = (*(u8 *)data_02120320 + 0x1);
    *(u8 *)data_02120320 = t0;
    if ((u32)*(u8 *)data_02120320 >= (u32)0x78) {
        func_0207f11c((u32)func_02085d90, t0);
    }
}

#pragma thumb reset
