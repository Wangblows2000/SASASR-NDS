/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MB_EndToIdle();

void MultibootParent_Cancel(u8 *p0) {
    s32 t0 = *(u16 *)p0;
    if (t0 != 6) {
        if (t0 != 0) {
            if (t0 == 5) {
                *(u16 *)p0 = 0;
                return;
            }
            *(u16 *)p0 = 6;
            MB_EndToIdle(p0, 6);
        }
    }
}

#pragma thumb reset
