/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mov_parent[];

void DWCi_MOV_ParentSetCompleted(void) {
    *(u8 *)((u8 *)*(u32 *)sWork_mov_parent + 0xa90) = 0xc;
}

#pragma thumb reset
