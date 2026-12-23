#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    u32 state;
    u8 pad14[0x31b0 - 0x14];
    u8 f31b0;
    u8 f31b1;
    u8 f31b2;
    u8 f31b3;
    u8 f31b4;
    u8 f31b5;
} UnkStruct_0204483c;

void WfcLink_HandleError(UnkStruct_0204483c *o);
s32 DWC_GetNumConnectionHost(void);
void DWC_CloseAllConnectionsHard(void);
void DWC_ShutdownFriendsMatch(void);
s32 NetLink_GetState(UnkStruct_0204483c *o);
void DWC_RnkShutdown(void);
BOOL DWC_CleanupInetAsync(void);
void OS_Sleep(u32 ms);

void WfcLink_HandleShutdown(UnkStruct_0204483c *o)
{
    o->f31b3 = 0;
    WfcLink_HandleError(o);
    if (o->f31b4 != 0) {
        if (DWC_GetNumConnectionHost() > 1) {
            DWC_CloseAllConnectionsHard();
        }
        DWC_ShutdownFriendsMatch();
        if (NetLink_GetState(o) == 6) {
            o->state = 4;
        }
        o->f31b4 = 0;
        o->f31b0 = 1;
    }
    if (NetLink_GetState(o) == 7 || NetLink_GetState(o) == 6 || NetLink_GetState(o) == 4 || NetLink_GetState(o) == 3) {
        o->state = 4;
    }
    if (o->f31b5 != 0) {
        DWC_RnkShutdown();
        o->f31b5 = 0;
    }
    if (NetLink_GetState(o) != 9) {
        while (!DWC_CleanupInetAsync()) {
            OS_Sleep(4);
        }
        o->state = 9;
    }
    o->f31b1 = 1;
}

#pragma thumb reset
