/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 SNDi_SharedWork[];
s32 DC_InvalidateRange();

s32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(*(u32 *)SNDi_SharedWork, 4);
    return *(u32 *)*(u32 *)SNDi_SharedWork;
}

#pragma thumb reset
