#include <nitro/types.h>
#include "w63/work.h"

#pragma thumb on

void MI_CpuCopy8(const void *src, void *dst, u32 size);
s32 DWCi_MOV_WH_GetSystemState(void);
BOOL DWCi_MOV_WH_StepDataSharing(UnkWork63_02120388 *w);
s32 DWCi_MOV_WH_GetBitmap(void);
void *DWCi_MOV_WH_GetSharedDataAdr(u16 i);

void DWCi_MOV_ParentExchangeData(u16 a, u16 b, void *src) {
    u16 i;
    if (sWork_mov_parent->fa93 == 1) {
        *(u16 *)sWork_mov_parent->fab0 = a;
        ((u16 *)sWork_mov_parent->fab0)[1] = b;
        MI_CpuCopy8(src, sWork_mov_parent->fab0 + 4, 0x40);
    } else {
        sWork_mov_parent->f204++;
        *(u16 *)sWork_mov_parent->fab0 = 0xbc;
        sWork_mov_parent->fab0[4] = sWork_mov_parent->fa92;
    }
    if (DWCi_MOV_WH_GetSystemState() == 5) {
        if (!DWCi_MOV_WH_StepDataSharing(sWork_mov_parent)) {
            sWork_mov_parent->f204 += 4;
            return;
        }
        if (sWork_mov_parent->fa93 == 0) {
            sWork_mov_parent->f204++;
        } else {
            sWork_mov_parent->f204 = 0;
            if (DWCi_MOV_WH_GetBitmap() != 3) {
                sWork_mov_parent->fa90 = 0x1b;
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            void *p = DWCi_MOV_WH_GetSharedDataAdr(i);
            if (p) {
                MI_CpuCopy8(p, sWork_mov_parent->f100[i], 0x44);
                sWork_mov_parent->f208[i] = 1;
            } else {
                sWork_mov_parent->f208[i] = 0;
            }
        }
    }
}

#pragma thumb reset
