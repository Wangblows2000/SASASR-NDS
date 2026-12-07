/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129536[];
s32 func_020cfef0();

void func_020d004c(void) {
    func_020cfef0(data_02129536);
}

#pragma thumb reset
