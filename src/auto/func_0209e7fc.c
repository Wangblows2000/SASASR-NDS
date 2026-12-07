/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209dd6c();
extern u8 data_0210f4fc[];
s32 func_0209c578();
s32 func_020ad50c();
s32 func_0209ae30();

s32 func_0209e7fc(void) {
    s32 t0 = func_0209dd6c();
    if (*(u32 *)((u8 *)t0 + 0xc) == 0) {
        func_0209c578(0xa, 0, 0xf, data_0210f4fc);
        return 3;
    }
    func_020ad50c(*(u32 *)t0);
    func_0209ae30(*(u32 *)((u8 *)t0 + 0x8));
    func_0209ae30(*(u32 *)((u8 *)t0 + 0x4));
    *(u32 *)((u8 *)t0 + 0xc) = 0;
    return 0;
}

#pragma thumb reset
