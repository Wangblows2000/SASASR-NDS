#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u8 *f4;
    u8 pad8[8];
    u32 state;
    u8 pad14[0x3330 - 0x14];
    u32 f3330;
} UnkStruct_02044ccc;

BOOL WfcLink_PollError(UnkStruct_02044ccc *o);
u32 DWC_GetMyAID(void);
void WfcLink_AddPeer(UnkStruct_02044ccc *o, u32 id);
u32 NetSession_GetPlayerMask(u8 *p);
u32 DWC_GetAIDBitmap(void);
u32 NetSession_GetLocalPlayer(u8 *p);
u32 DWC_GetGroupID(void);

void WfcLink_HandleFriendMatchConnected(UnkStruct_02044ccc *o, s32 ev, s32 a, s32 b, s32 c)
{
    u32 old, cur, diff, i;
    if (ev == 10) {
        WfcLink_PollError(o);
        return;
    }
    if (ev == 0) {
        if (a != 0) {
            if (b != 0 || c != 0) {
                o->state = 4;
            }
            return;
        }
        WfcLink_AddPeer(o, DWC_GetMyAID());
        old = NetSession_GetPlayerMask(o->f4);
        cur = DWC_GetAIDBitmap();
        diff = cur & (old ^ cur);
        for (i = 0; i < 4; i++) {
            if ((1 << i) & diff) {
                WfcLink_AddPeer(o, i);
            }
        }
        o->state = 7;
        o->f3330 = NetSession_GetLocalPlayer(o->f4) + 1;
        if (o->f3330 == 4) {
            o->f3330 = 0;
        }
        *(u32 *)(o->f4 + 0xd8) = DWC_GetGroupID();
    } else {
        WfcLink_PollError(o);
    }
}

#pragma thumb reset
