/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209adb0();
s32 func_0209ade0();

void func_0209af50(s32 p0, s32 p1, s32 p2) {
    func_0209adb0(p0, p2);
    func_0209ade0(p0, p1, p2);
}

#pragma thumb reset
