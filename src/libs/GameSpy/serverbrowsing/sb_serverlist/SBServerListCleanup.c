/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SBServerListDisconnect();
s32 SBServerListClear();
s32 SBRefStrHashCleanup();
s32 ArrayFree();

void SBServerListCleanup(u8 *p0) {
    SBServerListDisconnect();
    SBServerListClear(p0);
    SBRefStrHashCleanup(p0);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        ArrayFree(t0);
    }
    *(u32 *)((u8 *)p0 + 0x4) = 0;
}

#pragma thumb reset
