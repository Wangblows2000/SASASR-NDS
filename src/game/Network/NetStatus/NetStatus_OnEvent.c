#include <nitro/types.h>

#pragma thumb on

typedef struct {
    vu8 b0;
    vu8 mask;
    vu8 busy;
    vu8 slot;
    vu32 f4;
    vu32 time;
    vu32 flags;
    vu32 state;
} State_0203ff20;

typedef struct {
    u32 f0;
    vu32 f4;
    s32 type;
    u8 fc[4];
    u8 f10[4];
} Msg_0203ff20;

extern State_0203ff20 sNetStatus;
extern void *gRaceResults;
extern void *data_027e018c;

void RaceResults_RemoveWinPlayer(void *p, u8 n);
void RaceResults_ClearWinPlayers(void *p);
void NetManager_GetSession(void *p);
s32 NetSession_GetRemotePlayerMask(void);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void NetStatus_SetError(u32 a, u32 b);
s32 NetManager_GetLinkType(void *p);
void NetManager_GetClientLink(void *p);
void NetManager_GetHostLink(void *p);
void WirelessClientLink_GetWmError(void);
void WirelessHostLink_GetWmError(void);

void NetStatus_OnEvent(void *unused, Msg_0203ff20 *m)
{

    switch (m->type) {
    case 11: {
        u8 n = m->fc[0];
        RaceResults_RemoveWinPlayer(gRaceResults, n);
        if (sNetStatus.busy == 0) {
            NetManager_GetSession(data_027e018c);
            if (NetSession_GetRemotePlayerMask() == 0) {
                sNetStatus.state = 2;
                sNetStatus.time = *(vu32 *)0x02fffc3c;
                sNetStatus.flags |= 6;
            } else {
                sNetStatus.state = 1;
                sNetStatus.time = *(vu32 *)0x02fffc3c;
                sNetStatus.flags |= 2;
            }
            sNetStatus.slot = n;
            sNetStatus.mask |= (u8)(1 << n);
        }
        break;
    }
    case 10:
        RaceResults_ClearWinPlayers(gRaceResults);
        if (sNetStatus.busy != 0) {
            return;
        }
        sNetStatus.state = 3;
        sNetStatus.time = *(vu32 *)0x02fffc3c;
        sNetStatus.flags |= 7;
        return;
    case 13: {
        u32 a;
        u32 b;
        RaceResults_ClearWinPlayers(gRaceResults);
        MI_CpuCopy8(m->fc, &a, 4);
        MI_CpuCopy8(m->f10, &b, 4);
        NetStatus_SetError(a, b);
        sNetStatus.state = 4;
        sNetStatus.time = *(vu32 *)0x02fffc3c;
        sNetStatus.flags |= 8;
        return;
    }
    case 15:
        RaceResults_ClearWinPlayers(gRaceResults);
        switch (NetManager_GetLinkType(data_027e018c)) {
        case 0:
            break;
        case 2:
            NetManager_GetClientLink(data_027e018c);
            WirelessClientLink_GetWmError();
            sNetStatus.state = 5;
            sNetStatus.time = *(vu32 *)0x02fffc3c;
            sNetStatus.flags |= 0x10;
            return;
        case 1:
            NetManager_GetHostLink(data_027e018c);
            WirelessHostLink_GetWmError();
            sNetStatus.state = 5;
            sNetStatus.time = *(vu32 *)0x02fffc3c;
            sNetStatus.flags |= 0x10;
            break;
        case 3:
            break;
        }
        break;
    }
}

#pragma thumb reset
