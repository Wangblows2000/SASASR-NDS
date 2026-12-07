/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_020ad70c();

void func_020972ac(void) {
    s32 t0 = func_020996c0();
    *(u8 *)((u8 *)t0 + 0x629) = 1;
    s32 t1 = func_020996c0(t0, 1);
    func_020ad70c(*(u32 *)*(u32 *)((u8 *)t1 + 0x4));
    s32 t2 = func_020996c0();
    *(u8 *)((u8 *)t2 + 0x629) = 0;
}

#pragma thumb reset
