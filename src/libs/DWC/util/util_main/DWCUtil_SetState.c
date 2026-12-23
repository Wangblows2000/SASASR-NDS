/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gDWCUtil[];

void DWCUtil_SetState(s32 p0) {
    *(u32 *)((u8 *)gDWCUtil + 0xc) = p0;
}

#pragma thumb reset
