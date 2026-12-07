/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02000b64();
s32 func_020c9564();
s32 func_020c96c4();
s32 func_020d86f4();
extern u8 data_02128940[];
s32 func_020c981c();

void func_020c9e20(s32 p0, s32 p1, s32 p2) {
    func_02000b64(0x2000c6c);
    func_020c9564();
    s32 t0 = func_020c96c4();
    if ((s32)p0 != (t0 & (s32)p0)) {
        func_020d86f4((t0 & (s32)p0));
    }
    func_020c981c(data_02128940, 1, p1, p2);
}

#pragma thumb reset
