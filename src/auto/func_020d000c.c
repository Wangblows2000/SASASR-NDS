/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212952e[];
s32 func_020cfef0();

void func_020d000c(void) {
    func_020cfef0(data_0212952e);
}

#pragma thumb reset
