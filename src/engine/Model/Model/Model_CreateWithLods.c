/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 Model_ctor();

void Model_CreateWithLods(s32 p0, s32 p1) {
    s32 t0 = _Znwm(0x88);
    if (t0 != 0) {
        Model_ctor(t0, p0, p1);
    }
}

#pragma thumb reset
