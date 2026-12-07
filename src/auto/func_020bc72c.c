/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020bb46c();
s32 func_020bb410();
s32 func_020bb42c();
s32 func_020bc4fc();
s32 func_020bb4a0();

s32 func_020bc72c(s32 p0, s32 p1, s32 p2) {
    if ((s32)p1 == 0) {
        return -1;
    }
    func_020bb46c(p0);
    func_020bb410();
    func_020bb42c(0, 0x35, p1);
    s32 t0 = func_020bc4fc(p0, 1, p2, 0, 0);
    func_020bb4a0();
    return t0;
}

#pragma thumb reset
