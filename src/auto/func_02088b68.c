/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120364[];
s32 func_020d5208();

void func_02088b68(s32 p0) {
    func_020d5208((*(u32 *)data_02120364 + 0x440), p0, 0x20);
}

#pragma thumb reset
