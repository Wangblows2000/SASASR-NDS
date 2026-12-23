/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mov_parent[];
s32 DWCi_MOV_MBP_Init();

void DWCi_MOV_ParentStartMultiboot(void) {
    DWCi_MOV_MBP_Init(*(u32 *)((u8 *)*(u32 *)sWork_mov_parent + 0xac8), *(u16 *)((u8 *)*(u32 *)sWork_mov_parent + 0x648), *(u32 *)sWork_mov_parent);
}

#pragma thumb reset
