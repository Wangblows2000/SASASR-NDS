/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020a0f0c();
s32 func_0208ef38();
s32 func_020758ec();
s32 func_0208eef0();

void func_0208edc0(s32 p0) {
    func_020a0f0c();
    s32 t0 = func_0208ef38(p0);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x10);
        if (t1 != 0) {
            func_020758ec(4, t1, 0);
        }
        func_0208eef0(t0);
    }
}

#pragma thumb reset
