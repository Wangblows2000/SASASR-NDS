/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gDWCUtil[];

void DWCUtil_SetTransition(s32 p0, s32 p1) {
    *(u32 *)((u8 *)gDWCUtil + 0x10) = p0;
    *(u32 *)((u8 *)gDWCUtil + 0x14) = p1;
}

#pragma thumb reset
