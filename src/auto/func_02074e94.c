/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02074d8c();
s32 func_02074e48();

void func_02074e94(s32 p0) {
    s32 t0 = func_02074d8c();
    func_02074e48(p0, (t0 & ~0x3c));
}

#pragma thumb reset
