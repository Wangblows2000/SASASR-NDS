/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void SymbolDisposeCallback(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p2 + 0x94) = 0;
}

#pragma thumb reset
