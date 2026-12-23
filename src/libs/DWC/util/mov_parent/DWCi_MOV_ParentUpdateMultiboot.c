#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

s32 DWCi_MOV_MBP_GetState(void);
BOOL DWCi_MOV_MBP_GetChildBmp(s32 k);
void DWCi_MOV_MBP_Start(void *p, u16 v);
BOOL DWCi_MOV_MBP_IsBootableAll(void);
void DWCi_MOV_MBP_StartRebootAll(void);
void DWCi_MOV_MBP_Cancel(void);
s32 DWCi_MOV_WH_GetSystemState(void);
void DWCi_MOV_WH_End(void);

void DWCi_MOV_ParentUpdateMultiboot(void) {
    switch (DWCi_MOV_MBP_GetState()) {
    case 1:
        DWCi_MOV_MBP_Start(sWork_mov_parent->fab4, sWork_mov_parent->f64a);
        return;
    case 2:
        if (DWCi_MOV_MBP_GetChildBmp(2)) {
            sWork_mov_parent->fa90 = 5;
            return;
        }
        if (DWCi_MOV_MBP_GetChildBmp(3) || DWCi_MOV_MBP_GetChildBmp(4)) {
            sWork_mov_parent->fa90 = 6;
            return;
        }
        if (sWork_mov_parent->fa90 == 5 && !DWCi_MOV_MBP_GetChildBmp(2)) {
            sWork_mov_parent->fa90 = 13;
        }
        return;
    case 3:
        if (DWCi_MOV_MBP_IsBootableAll()) {
            DWCi_MOV_MBP_StartRebootAll();
            return;
        }
        if ((u8)(sWork_mov_parent->fa90 + 250) <= 1 && !DWCi_MOV_MBP_GetChildBmp(3)) {
            sWork_mov_parent->fa90 = 18;
        }
        return;
    case 5:
        sWork_mov_parent->fa90 = 7;
        return;
    case 7:
        DWCi_MOV_MBP_Cancel();
        sWork_mov_parent->fa90 = 1;
        return;
    case 0:
        switch (DWCi_MOV_WH_GetSystemState()) {
        case 1:
            DWCi_MOV_WH_End();
            return;
        case 0:
            sWork_mov_parent->fa90 = 0x1f;
            return;
        case 3:
            return;
        default:
            sWork_mov_parent->fa90 = 0x1f;
            return;
        }
    }
}

#pragma thumb reset
