/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_02099df4();
s32 func_02096c24();
s32 func_02096ba4();

void func_02096b80(void) {
    s32 t0 = func_020996c0();
    *(u8 *)((u8 *)t0 + 0x5f9) = 0;
    s32 t1 = func_02099df4(t0, 0x5f9, 0);
    if (t1 != 0) {
        func_02096c24();
        return;
    }
    func_02096ba4();
}

#pragma thumb reset
