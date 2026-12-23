/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gDWCUtil[];

s32 DWCUtil_HasOption(s32 p0) {
    if (((s32)p0 & ((u32)*(u32 *)((u8 *)gDWCUtil + 0x8) >> 4)) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
