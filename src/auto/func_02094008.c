/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020918f8();
s32 func_020996c0();
s32 func_020b0b84();

void func_02094008(void) {
    s32 t0 = func_020918f8();
    if (t0 == 3) {
        s32 t1 = func_020996c0();
        *(u8 *)((u8 *)t1 + 0x17) = 0;
        s32 t2 = func_020996c0();
        *(u32 *)((u8 *)t2 + 0x790) = 0;
        s32 t3 = func_020996c0(t2, 0x790);
        func_020b0b84(*(u32 *)((u8 *)t3 + 0x10));
    }
}

#pragma thumb reset
