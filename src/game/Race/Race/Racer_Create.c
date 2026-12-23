/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 Racer_ctor();

void Racer_Create(void) {
    s32 t0 = _Znwm(0xc74);
    if (t0 != 0) {
        Racer_ctor();
    }
}

#pragma thumb reset
