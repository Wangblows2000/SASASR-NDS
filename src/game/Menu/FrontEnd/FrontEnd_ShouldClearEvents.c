/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FrontEnd_ShouldClearEvents(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x795);
}

#pragma thumb reset
