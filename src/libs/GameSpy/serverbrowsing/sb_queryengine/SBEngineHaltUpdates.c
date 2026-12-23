/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FIFOClear();

void SBEngineHaltUpdates(s32 p0) {
    FIFOClear(((u8 *)p0 + 0x14));
    FIFOClear(((u8 *)p0 + 0x8));
}

#pragma thumb reset
