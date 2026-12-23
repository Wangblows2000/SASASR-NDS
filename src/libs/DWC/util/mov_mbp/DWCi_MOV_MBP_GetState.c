/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mov_mbp[];

s32 DWCi_MOV_MBP_GetState(void) {
    return *(u16 *)*(u32 *)sWork_mov_mbp;
}

#pragma thumb reset
