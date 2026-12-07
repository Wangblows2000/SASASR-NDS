/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118470[];
s32 func_02049398();

void func_0204af90(void) {
    func_02049398(*(u32 *)data_02118470);
}

#pragma thumb reset
