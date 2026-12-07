/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129538[];
s32 func_020cfef0();

void func_020d005c(void) {
    func_020cfef0(data_02129538);
}

#pragma thumb reset
