/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129538[];
s32 func_020cfdf0();

void func_020cfea0(void) {
    func_020cfdf0(data_02129538);
}

#pragma thumb reset
