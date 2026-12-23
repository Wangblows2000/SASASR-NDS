#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

extern void DWCi_MOV_ParentResetSession(void);
extern BOOL DWCi_MOV_WH_Initialize(void);

BOOL DWCi_MOV_ParentStart(void) {
    switch (sWork_mov_parent->fa90) {
    case 1:
    case 0x1a:
    case 0x1d:
        DWCi_MOV_ParentResetSession();
        DWCi_MOV_WH_Initialize();
        sWork_mov_parent->fa90 = 2;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
