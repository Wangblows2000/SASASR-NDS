/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sStatics_nonport[];

s32 GOAGetLastError(void) {
    return *(u32 *)((u8 *)sStatics_nonport + 0x4);
}

#pragma thumb reset
