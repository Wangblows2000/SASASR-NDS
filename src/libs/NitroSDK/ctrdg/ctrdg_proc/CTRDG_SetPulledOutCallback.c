/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_ctrdg_proc[];

void CTRDG_SetPulledOutCallback(s32 p0) {
    *(u32 *)((u8 *)sWork_ctrdg_proc + 0x18) = p0;
}

#pragma thumb reset
