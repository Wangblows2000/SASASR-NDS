/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSaveCardForceError[];

s32 SaveCard_HasError(s32 p0) {
    if (*(u8 *)sSaveCardForceError != 0) {
        return 1;
    }
    return *(u8 *)((u8 *)p0 + 0x20e);
}

#pragma thumb reset
