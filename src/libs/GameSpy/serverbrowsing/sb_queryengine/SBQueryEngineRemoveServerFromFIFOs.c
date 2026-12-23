/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FIFORemove();

void SBQueryEngineRemoveServerFromFIFOs(s32 p0, s32 p1) {
    s32 t0 = FIFORemove(((u8 *)p0 + 0x8));
    if (t0 == 0) {
        FIFORemove(((u8 *)p0 + 0x14), p1);
    }
}

#pragma thumb reset
