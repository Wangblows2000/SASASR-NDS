/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02000b64();
s32 func_02075790();

void func_0207576c(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_02000b64(0x2000bd4);
    func_02075790(1, p0, p1, p2, p3);
}

#pragma thumb reset
