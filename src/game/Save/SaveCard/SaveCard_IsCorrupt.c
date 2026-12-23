/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSaveCardForceError[];

s32 SaveCard_IsCorrupt(s32 p0) {
    if (*(u8 *)((u8 *)sSaveCardForceError + 0x1) != 0) {
        return 1;
    }
    return *(u8 *)((u8 *)p0 + 0x20f);
}

#pragma thumb reset
