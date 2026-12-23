/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mov_mbp[];

void DWCi_MOV_MBP_ChangeState(s32 p0) {
    *(u16 *)*(u32 *)sWork_mov_mbp = p0;
}

#pragma thumb reset
