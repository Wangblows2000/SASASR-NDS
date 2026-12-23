/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mov_parent[];
s32 MI_CpuFill8();

void DWCi_MOV_ParentClearBuffers(void) {
    MI_CpuFill8((*(u32 *)sWork_mov_parent + 0x100), 0, 0x100);
    MI_CpuFill8(*(u32 *)sWork_mov_parent, 0, 0x100);
    *(u32 *)((u8 *)*(u32 *)sWork_mov_parent + 0xab0) = *(u32 *)sWork_mov_parent;
}

#pragma thumb reset
