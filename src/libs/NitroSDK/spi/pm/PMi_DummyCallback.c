/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void PMi_DummyCallback(s32 p0, u8 *p1) {
    if ((s32)p1 != 0) {
        *(u32 *)p1 = p0;
    }
}

#pragma thumb reset
