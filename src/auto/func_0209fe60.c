/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209c69c();
extern u8 data_0210f830[];
s32 func_0209c578();

s32 func_0209fe60(s32 p0, u8 *p1) {
    if ((s32)p1 != 0) {
        s32 t0 = *(u32 *)p1;
        if (t0 != 0) {
            func_0209c69c(t0);
            *(u32 *)p1 = 0;
        }
        *(u32 *)((u8 *)p1 + 0x8) = 0;
        *(u32 *)((u8 *)p1 + 0xc) = 0;
    }
    func_0209c578(8, 4, 0xf, data_0210f830);
    return 1;
}

#pragma thumb reset
