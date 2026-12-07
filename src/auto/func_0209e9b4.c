/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209dd6c();
extern u8 data_0210f4fc[];
s32 func_0209c578();
s32 func_0209ae5c();

s32 func_0209e9b4(void) {
    s32 t0 = func_0209dd6c();
    if (*(u32 *)((u8 *)t0 + 0xc) == 0) {
        func_0209c578(0xa, 0, 0xf, data_0210f4fc);
        return 1;
    }
    s32 t1 = func_0209ae5c(*(u32 *)((u8 *)t0 + 0x8));
    if (t1 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
