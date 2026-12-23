/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 AnimPlayer_ctor();

void Model_CreateAnimPlayer(u8 *p0) {
    s32 t0 = _Znwm(0xb4);
    s32 v1 = t0;
    if (t0 != 0) {
        s32 t2 = AnimPlayer_ctor(v1, p0);
        v1 = t2;
    }
    *(u32 *)((u8 *)p0 + 0x10) = v1;
}

#pragma thumb reset
