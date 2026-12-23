#include <nitro/types.h>
#include "w63/work.h"

void DWCi_MOV_ParentStart(void);
void DWCi_MOV_ParentUpdateMeasureChannel(void);
void DWCi_MOV_ParentStartMultiboot(void);
void DWCi_MOV_ParentUpdateMultiboot(void);
void DWCi_MOV_ParentPrepareDataSharing(void);
void DWCi_MOV_ParentUpdateDataSharing(void);
void DWCi_MOV_ParentSetCompleted(void);
void DWCi_MOV_ParentEndWireless(void);
void MB_EndToIdle(void);
BOOL DWCi_MOV_WH_GetSystemState(void);
void DWCi_MOV_WH_End(void);
void DWCi_MOV_WH_Finalize(void);

#pragma thumb on
void DWCi_MOV_ParentUpdate(void)
{
    u32 n;
    switch (sWork_mov_parent->fa90) {
    case 0:
        break;
    case 1:
        if (sWork_mov_parent->faac == 1) {
            sWork_mov_parent->faac = 0;
            DWCi_MOV_ParentStart();
        } else if (sWork_mov_parent->faac == 2) {
            sWork_mov_parent->faac = 0;
            sWork_mov_parent->fa90 = 0x22;
        }
        break;
    case 2:
        DWCi_MOV_ParentUpdateMeasureChannel();
        break;
    case 3:
        DWCi_MOV_ParentStartMultiboot();
        sWork_mov_parent->fa90 = 4;
        break;
    case 4:
        sWork_mov_parent->fa98++;
        DWCi_MOV_ParentUpdateMultiboot();
        break;
    case 5:
    case 6:
        DWCi_MOV_ParentUpdateMultiboot();
        break;
    case 7:
        DWCi_MOV_ParentPrepareDataSharing();
        break;
    case 8:
    case 9:
    case 10:
        DWCi_MOV_ParentUpdateDataSharing();
        break;
    case 11:
        DWCi_MOV_ParentSetCompleted();
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    case 16:
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x11;
        break;
    case 17:
        if (sWork_mov_parent->fa9c++ > 0x1e) {
            DWCi_MOV_ParentEndWireless();
        }
        break;
    case 18:
        MB_EndToIdle();
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x16;
        break;
    case 19:
        if (sWork_mov_parent->fa9c++ > 0x1e && DWCi_MOV_WH_GetSystemState() == TRUE) {
            DWCi_MOV_WH_End();
            sWork_mov_parent->fa90 = 0x14;
        }
        break;
    case 20:
        break;
    case 21:
        DWCi_MOV_WH_Finalize();
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x16;
        break;
    case 22:
        if (sWork_mov_parent->fa9c++ > 0x1e && DWCi_MOV_WH_GetSystemState() == TRUE) {
            DWCi_MOV_WH_End();
            sWork_mov_parent->fa90 = 0x17;
        }
        break;
    case 23:
        break;
    case 24:
        DWCi_MOV_WH_Finalize();
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x19;
        break;
    case 25:
        if (sWork_mov_parent->fa9c++ > 0x1e && DWCi_MOV_WH_GetSystemState() == TRUE) {
            DWCi_MOV_WH_End();
            sWork_mov_parent->fa90 = 0x1a;
        }
        break;
    case 26:
        break;
    case 27:
        DWCi_MOV_WH_Finalize();
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x1c;
        break;
    case 28:
        if (sWork_mov_parent->fa9c++ > 0x1e) {
            if (DWCi_MOV_WH_GetSystemState() == TRUE) {
                DWCi_MOV_WH_End();
                sWork_mov_parent->fa90 = 0x1d;
            } else {
                n = sWork_mov_parent->fa9c;
                if (n % 0x1e == 1 && n > 0x37) {
                    DWCi_MOV_WH_Finalize();
                }
            }
        }
        break;
    case 29:
        break;
    case 31:
        break;
    case 32:
        DWCi_MOV_WH_Finalize();
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x21;
        break;
    case 33:
        if (sWork_mov_parent->fa9c++ > 0x1e && DWCi_MOV_WH_GetSystemState() == TRUE) {
            DWCi_MOV_WH_End();
            sWork_mov_parent->fa90 = 0x22;
        }
        break;
    case 34:
        break;
    case 30:
        DWCi_MOV_WH_Finalize();
        break;
    }
}
#pragma thumb reset
