/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02128940[];
s32 func_020c981c();

void func_020c96d8(void) {
    func_020c981c(data_02128940, 0, 0, 0);
}

#pragma thumb reset
