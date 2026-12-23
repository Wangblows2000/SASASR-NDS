#include <nitro/types.h>

#pragma thumb on

s32 DWC_CheckProfanityProcess(void);
void OS_Sleep(u32 ms);
void DWC_ProcessFriendsMatch(void);
BOOL WfcLink_PollError(u8 *o);
void WfcLink_HandleError(u8 *o);

BOOL WfcLink_WaitNameCheck(u8 *o, s32 flag)
{
    s32 s = DWC_CheckProfanityProcess();
    while (s == 1) {
        OS_Sleep(16);
        if (flag == 1) {
            DWC_ProcessFriendsMatch();
        }
        if (WfcLink_PollError(o)) {
            WfcLink_HandleError(o);
            return FALSE;
        }
        if (o[0x31b6] != 0) {
            return FALSE;
        }
        s = DWC_CheckProfanityProcess();
    }
    switch (s) {
    case 0:
    default:
        return TRUE;
    case 3:
        if (WfcLink_PollError(o)) {
            WfcLink_HandleError(o);
        }
        return FALSE;
    case 2:
        return TRUE;
    }
}

#pragma thumb reset
