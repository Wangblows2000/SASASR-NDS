/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120364[];
s32 func_02089150();

void func_02088b50(s32 p0) {
    func_02089150(p0, (*(u32 *)data_02120364 + 0x4cc), *(u32 *)data_02120364);
}

#pragma thumb reset
