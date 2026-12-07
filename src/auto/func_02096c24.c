/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02096ba4();
s32 func_020996c0();

void func_02096c24(void) {
    func_02096ba4();
    s32 t0 = func_020996c0();
    *(u8 *)((u8 *)t0 + 0x62f) = 0;
}

#pragma thumb reset
