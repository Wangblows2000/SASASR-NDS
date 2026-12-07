/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_020972ac();
s32 func_02097090();

void func_02097214(void) {
    s32 t0 = func_020996c0();
    s32 t1 = *(u8 *)((u8 *)t0 + 0x15);
    if (t1 != 2) {
        s32 t2 = func_020996c0(t1);
        s32 t3 = *(u8 *)((u8 *)t2 + 0x15);
        if (t3 != 3) {
            func_020972ac(t3);
            func_02097090(1);
        }
    }
}

#pragma thumb reset
