/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d5c[];
s32 func_02099f50();

void func_0209a7cc(void) {
    *(u32 *)data_02120d5c = 0;
    func_02099f50(data_02120d5c, 0);
}

#pragma thumb reset
