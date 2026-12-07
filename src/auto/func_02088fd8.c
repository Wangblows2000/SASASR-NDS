/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120364[];
s32 func_020d5174();
s32 func_02089068();

void func_02088fd8(s32 p0) {
    u32 t0 = *(u32 *)data_02120364;
    func_020d5174((t0 + ((s32)p0 << 8)), 0, 0xef);
    *(u8 *)((t0 + ((s32)p0 << 8)) + 0xe7) = 0xff;
    func_02089068(p0, 0xff);
}

#pragma thumb reset
