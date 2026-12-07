/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064b14();

void func_020077bc(void) {
    func_02064b14(data_02118c0c, 0xa443f70, 0xf5fda6b0, 0xf5fda6b0, 0);
}

#pragma thumb reset
