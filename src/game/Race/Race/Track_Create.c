/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 Track_ctor();

void Track_Create(void) {
    s32 t0 = _Znwm(0x2724);
    if (t0 != 0) {
        Track_ctor();
    }
}

#pragma thumb reset
