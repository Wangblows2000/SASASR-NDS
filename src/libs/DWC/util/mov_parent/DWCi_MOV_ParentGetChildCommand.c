/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mov_parent[];

s32 DWCi_MOV_ParentGetChildCommand(void) {
    return *(u16 *)((u8 *)*(u32 *)sWork_mov_parent + 0x144);
}

#pragma thumb reset
