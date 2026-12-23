#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

extern void DWCi_MOV_WH_SetGgid(u32 v);
extern u16 WM_GetNextTgid(void);
extern void MI_CpuCopy8(const void *src, void *dst, u32 size);

void DWCi_MOV_ParentResetSession(void) {
    DWCi_MOV_WH_SetGgid(sWork_mov_parent->fac8);
    sWork_mov_parent->fa90 = 1;
    sWork_mov_parent->f648 = WM_GetNextTgid();
    MI_CpuCopy8(sWork_mov_parent->faa4, sWork_mov_parent->fa50, 0x40);
    sWork_mov_parent->fa93 = 0;
    sWork_mov_parent->f204 = 0;
    sWork_mov_parent->f648++;
}

#pragma thumb reset
