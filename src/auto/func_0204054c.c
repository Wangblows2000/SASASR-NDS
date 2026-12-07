/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02048aa4();

void func_0204054c(u8 *p0) {
    func_02048aa4();
    *(u8 *)((u8 *)p0 + 0x15) = 1;
}

#pragma thumb reset
