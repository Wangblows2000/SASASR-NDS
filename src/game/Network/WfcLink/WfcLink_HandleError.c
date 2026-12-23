#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

s32 NetLink_GetState(UnkStruct_wlobj *p);
s32 DWC_GetNumConnectionHost(void);
void DWC_CloseAllConnectionsHard(void);
void DWC_ShutdownFriendsMatch(void);
void DWC_RnkShutdown(void);

void WfcLink_HandleError(UnkStruct_wlobj *p) {
    BOOL ret = FALSE;
    switch (p->f31c0) {
    case 3:
        p->f31b3 = ret;
        p->f31b4 = ret;
        if (DWC_GetNumConnectionHost() > 1) {
            DWC_CloseAllConnectionsHard();
        }
        DWC_ShutdownFriendsMatch();
        p->f10 = 3;
        if (p->f31b8 != 9) {
            p->f31b8 = 0;
            p->f31bc = 0;
        }
        p->f31c0 = 0;
        ret = TRUE;
        p->f31b6 = ret;
        break;
    case 4:
        if (p->f31b5) {
            DWC_RnkShutdown();
        }
        p->f31b5 = 0;
        if (p->f31b8 != 9) {
            p->f31b8 = 0;
            p->f31bc = 0;
        }
        break;
    case 5:
        ret = TRUE;
        break;
    case 6:
        if (p->f31b4) {
            p->f31b3 = ret;
            p->f31b4 = ret;
            if (DWC_GetNumConnectionHost() > 1) {
                DWC_CloseAllConnectionsHard();
                p->f31b0 = ret;
            }
            DWC_ShutdownFriendsMatch();
        }
        if (NetLink_GetState(p) == 6) {
            p->f10 = 4;
        }
        if (p->f31b5) {
            DWC_RnkShutdown();
        }
        p->f31b5 = 0;
        ret = TRUE;
        break;
    case 2:
        if (p->f31b8 != 9) {
            p->f31b8 = ret;
            p->f31bc = ret;
        }
        break;
    case 0:
    case 1:
    case 7:
        break;
    }
    p->f31c0 = 0;
    if (ret) {
        p->f31b6 = 1;
    }
}

#pragma thumb reset
