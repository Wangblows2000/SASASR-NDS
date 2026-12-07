/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad76c();
s32 func_0209be4c();
extern u8 data_02120454[];
s32 func_02075758();

void func_02092278(void) {
    func_020ad76c();
    s32 t0 = func_0209be4c();
    *(u32 *)data_02120454 = t0;
    func_02075758(9, 0xfffe8515);
    *(u32 *)*(u32 *)((u8 *)data_02120454 + 0x4) = 0;
}

#pragma thumb reset
