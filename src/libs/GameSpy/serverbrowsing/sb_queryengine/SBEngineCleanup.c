/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 closesocket();
s32 FIFOClear();

void SBEngineCleanup(u8 *p0) {
    closesocket(*(u32 *)((u8 *)p0 + 0x20));
    *(u32 *)((u8 *)p0 + 0x20) = -1;
    FIFOClear(((u8 *)p0 + 0x14));
    FIFOClear(((u8 *)p0 + 0x8));
}

#pragma thumb reset
