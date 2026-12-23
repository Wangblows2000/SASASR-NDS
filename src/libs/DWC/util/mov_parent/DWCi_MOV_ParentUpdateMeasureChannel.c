#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

extern s32 DWCi_MOV_WH_GetSystemState(void);
extern BOOL DWCi_MOV_WH_StartMeasureChannel(void);
extern u16 DWCi_MOV_WH_GetMeasureChannel(void);
extern void DWCi_MOV_WH_Reset(void);
extern void OS_Terminate(void);

void DWCi_MOV_ParentUpdateMeasureChannel(void) {
    switch (DWCi_MOV_WH_GetSystemState()) {
    case 1:
        DWCi_MOV_WH_StartMeasureChannel();
        break;
    case 7:
        sWork_mov_parent->f64a = DWCi_MOV_WH_GetMeasureChannel();
        sWork_mov_parent->fa98 = 0;
        sWork_mov_parent->fa90 = 3;
        break;
    case 0:
        sWork_mov_parent->fa98 = 0;
        sWork_mov_parent->fa90 = 3;
        break;
    case 9:
        DWCi_MOV_WH_Reset();
        break;
    case 3:
        break;
    case 2:
    case 4:
    case 5:
    case 6:
    case 8:
    default:
        OS_Terminate();
        break;
    }
}

#pragma thumb reset
