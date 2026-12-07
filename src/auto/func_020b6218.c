/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b5490();
void func_020b6a0c();
s32 func_020deba4();
s32 func_020b5620();
s32 func_020b55c0();

void func_020b6218(void) {
    s32 t0 = func_020b5490();
    if (*(u8 *)((u8 *)t0 + 0x12dd) == 0) {
        *(u8 *)((u8 *)t0 + 0x12dd) = 1;
        s32 t1 = func_020deba4((u32)func_020b6a0c, 0x12dd, 1);
        if (t1 != 2) {
            func_020b5620(0xb);
            func_020b55c0(7, 0, 0, 0x24f);
        }
    }
}

#pragma thumb reset
