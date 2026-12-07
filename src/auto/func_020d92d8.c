/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129b4c[];
s32 func_020d72bc();

void func_020d92d8(void) {
    func_020d72bc(data_02129b4c);
}

#pragma thumb reset
