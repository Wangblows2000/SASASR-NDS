/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c2838();
extern u8 data_02115470[];

void func_0203eba0(void) {
    func_020c2838();
    *(u8 *)data_02115470 = 1;
}

#pragma thumb reset
