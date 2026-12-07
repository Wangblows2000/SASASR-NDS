/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02111b18[];
s32 func_020b0a9c();
s32 func_020b09f4();
s32 func_020b185c();

void func_020b09c8(s32 p0) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)data_02111b18;
    }
    if (*(u32 *)(v0 + 0xbc) != 0) {
        func_020b0a9c(v0);
    }
    func_020b09f4(v0);
    func_020b185c(v0);
}

#pragma thumb reset
