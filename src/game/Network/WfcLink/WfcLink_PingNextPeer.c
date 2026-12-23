#include <nitro/types.h>

#pragma thumb on

u32 NetSession_GetPlayerMask(u32);
u32 NetSession_GetLocalPlayer(u32);
BOOL DWC_Ping(u8);
BOOL WfcLink_PollError(void *);
void WfcLink_HandleError(void *);

typedef struct {
    u8 pad0[4];
    u32 h;
    u8 pad8[0x3338 - 8];
    u32 idx;
    u32 timer;
} UnkStruct_02044dd8;

void WfcLink_PingNextPeer(UnkStruct_02044dd8 *o) {
    u32 mask;
    u32 i;
    u32 cur;
    if (++o->timer >= 0x5a) {
        o->timer = 0;
        i = 0;
        mask = NetSession_GetPlayerMask(o->h);
        mask &= ~(1 << NetSession_GetLocalPlayer(o->h));
        if (mask != 0) {
            do {
                if (++o->idx >= 4) {
                    o->idx = 0;
                }
                cur = o->idx;
                if ((1 << cur) & mask) {
                    break;
                }
                i++;
            } while (i < 4);
            if (!DWC_Ping(cur)) {
                if (WfcLink_PollError(o)) {
                    WfcLink_HandleError(o);
                }
            }
        }
    }
}

#pragma thumb reset
