/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120ee8[];
extern u8 data_02120ee4[];
extern u8 data_02120ef0[];
s32 func_0209bdd8();
s32 func_0209c198();

void func_0209c6f8(void) {
    func_0209bdd8(*(u32 *)data_02120ee4, data_02120ef0, *(u32 *)((u8 *)data_02120ee4 + 0x4c), 0, data_02120ee8, 8);
    s32 t0 = func_0209c198();
    *(u32 *)((u8 *)data_02120ee4 + 0x50) = t0;
}

#pragma thumb reset
