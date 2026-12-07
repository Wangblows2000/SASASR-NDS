/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120350[];
s32 func_020d752c();
s32 func_020cf154();

void func_02088140(void) {
    s32 t0 = *(u32 *)data_02120350;
    if (*(u8 *)((u8 *)*(u32 *)data_02120350 + 0x604) != 0) {
        func_020d752c((t0 + 0x4), 0x600);
        func_020cf154((*(u32 *)data_02120350 + 0x4), 0, 0x600);
        *(u8 *)((u8 *)*(u32 *)data_02120350 + 0x604) = 0;
    }
}

#pragma thumb reset
