#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    u32 state;
    u8 pad14[0x31a8 - 0x14];
    u32 f31a8;
    u8 pad31ac[4];
    u8 f31b0;
} UnkStruct_02044a8c;

void WfcLink_OnNewClient(void);
void WfcLink_OnConnectionAttempt(void);
void WfcLink_OnHostConnected(void);
s32 DWC_SetupGameServer(s32 a, u8 b, void (*c)(void), u32 d, void (*e)(void), u32 f, void (*g)(void), u32 h, u32 i);
BOOL WfcLink_PollError(UnkStruct_02044a8c *o);
void WfcLink_HandleError(UnkStruct_02044a8c *o);

void WfcLink_StartHosting(UnkStruct_02044a8c *o, u8 *p)
{
    o->f31a8 = 4;
    o->state = 6;
    if (DWC_SetupGameServer(2, *p, WfcLink_OnHostConnected, 0, WfcLink_OnNewClient, 0, WfcLink_OnConnectionAttempt, 0, 0) == 0) {
        o->state = 4;
        if (WfcLink_PollError(o)) {
            WfcLink_HandleError(o);
        }
        o->f31b0 = 1;
    } else {
        o->f31b0 = 0;
        if (WfcLink_PollError(o)) {
            WfcLink_HandleError(o);
        }
    }
}

#pragma thumb reset
