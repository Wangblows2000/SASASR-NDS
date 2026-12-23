#include <nitro/types.h>
#include "game/Network/NetStatus.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/WirelessClientLink.h"
#include "game/Network/WirelessHostLink.h"
#include "game/Results/RaceResults.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct State_0203ff20 State_0203ff20;
typedef struct UnkStruct_020403e4 UnkStruct_020403e4;

struct UnkStruct_020403e4 {
    u8 pad0[4];
    u32 f4;
};

struct State_0203ff20 {
    vu8 b0;
    vu8 mask;
    vu8 busy;
    vu8 slot;
    vu32 f4;
    vu32 time;
    vu32 flags;
    vu32 state;
};

#pragma thumb on

void NetStatus_Reset(void) {
    *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0xc) = 0;
    *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x10) = 0;
    *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x8) = 0;
    *(u8 *)((u8 *)((u8 *)&sNetStatus) + 0x1) = 0;
    *(u8 *)((u8 *)((u8 *)&sNetStatus) + 0x3) = 0;
    *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x14) = 0;
    *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x4) = 0;
    *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x18) = 0;
    *(u8 *)((u8 *)&sNetStatus) = 0;
}

s32 NetStatus_HasRecentDisconnect(s32 p0) {
    if ((7 & *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0xc)) != 0) {
        if ((u32)(*(u32 *)0x2fffc3c - *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x8)) < (u32)(s32)p0) {
            return 1;
        }
    }
    return 0;
}

s32 NetStatus_GetFlags(void) {
    return *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0xc);
}

s32 NetStatus_GetLeftPlayer(void) {
    return *(u8 *)((u8 *)((u8 *)&sNetStatus) + 0x3);
}

void NetStatus_OnEvent(void *unused, WfcConfig *m)
{

    switch (m->friendCount) {
    case 11: {
        u8 n = ((u8 *)&m->records)[0];
        RaceResults_RemoveWinPlayer(gRaceResults, n);
        if ((*(State_0203ff20 *)&sNetStatus).busy == 0) {
            NetManager_GetSession((*(void * *)data_027e018c));
            if (((s32 (*)(void))NetSession_GetRemotePlayerMask)() == 0) {
                (*(State_0203ff20 *)&sNetStatus).state = 2;
                (*(State_0203ff20 *)&sNetStatus).time = *(vu32 *)0x02fffc3c;
                (*(State_0203ff20 *)&sNetStatus).flags |= 6;
            } else {
                (*(State_0203ff20 *)&sNetStatus).state = 1;
                (*(State_0203ff20 *)&sNetStatus).time = *(vu32 *)0x02fffc3c;
                (*(State_0203ff20 *)&sNetStatus).flags |= 2;
            }
            (*(State_0203ff20 *)&sNetStatus).slot = n;
            (*(State_0203ff20 *)&sNetStatus).mask |= (u8)(1 << n);
        }
        break;
    }
    case 10:
        RaceResults_ClearWinPlayers(gRaceResults);
        if ((*(State_0203ff20 *)&sNetStatus).busy != 0) {
            return;
        }
        (*(State_0203ff20 *)&sNetStatus).state = 3;
        (*(State_0203ff20 *)&sNetStatus).time = *(vu32 *)0x02fffc3c;
        (*(State_0203ff20 *)&sNetStatus).flags |= 7;
        return;
    case 13: {
        u32 a;
        u32 b;
        RaceResults_ClearWinPlayers(gRaceResults);
        MI_CpuCopy8(((u8 *)&m->records), &a, 4);
        MI_CpuCopy8(((u8 *)&m->recordSize), &b, 4);
        NetStatus_SetError(a, b);
        (*(State_0203ff20 *)&sNetStatus).state = 4;
        (*(State_0203ff20 *)&sNetStatus).time = *(vu32 *)0x02fffc3c;
        (*(State_0203ff20 *)&sNetStatus).flags |= 8;
        return;
    }
    case 15:
        RaceResults_ClearWinPlayers(gRaceResults);
        switch (NetManager_GetLinkType((*(void * *)data_027e018c))) {
        case 0:
            break;
        case 2:
            NetManager_GetClientLink((*(void * *)data_027e018c));
            ((void (*)(void))WirelessClientLink_GetWmError)();
            (*(State_0203ff20 *)&sNetStatus).state = 5;
            (*(State_0203ff20 *)&sNetStatus).time = *(vu32 *)0x02fffc3c;
            (*(State_0203ff20 *)&sNetStatus).flags |= 0x10;
            return;
        case 1:
            NetManager_GetHostLink((*(void * *)data_027e018c));
            ((void (*)(void))WirelessHostLink_GetWmError)();
            (*(State_0203ff20 *)&sNetStatus).state = 5;
            (*(State_0203ff20 *)&sNetStatus).time = *(vu32 *)0x02fffc3c;
            (*(State_0203ff20 *)&sNetStatus).flags |= 0x10;
            break;
        case 3:
            break;
        }
        break;
    }
}

void NetStatus_SetIgnoreDisconnects(s32 p0) {
    *(u8 *)((u8 *)((u8 *)&sNetStatus) + 0x2) = p0;
}

void NetStatus_SetError(s32 id, s32 mode) {
    sNetStatus.errorCode = id;
    sNetStatus.errorType = mode;
    if (id < 0) {
        id = -id;
        sNetStatus.errorCode = id;
    }
    sNetStatus.isMatchError = 0;
    if (id == 20108) {
        sNetStatus.errorTextKey = 0x16baae11;
        return;
    }
    if (id == 20110) {
        sNetStatus.errorTextKey = 0xa0d19084;
        return;
    }
    if (id == 20101 || (id >= 23000 && id <= 23999)) {
        sNetStatus.errorTextKey = 0x6193345f;
        return;
    }
    if (id == 51103) {
        sNetStatus.errorTextKey = 0xc5d99e50;
        return;
    }
    if (id == 80430) {
        sNetStatus.errorTextKey = 0xf15c697a;
        sNetStatus.isMatchError = 1;
        return;
    }
    if (id == 80431) {
        sNetStatus.errorTextKey = 0xab0ce58c;
        sNetStatus.isMatchError = 1;
        return;
    }
    if (id == 80432) {
        sNetStatus.errorTextKey = 0xdab451ac;
        sNetStatus.isMatchError = 1;
        return;
    }
    if ((id >= 52000 && id <= 52003) || (id >= 52010 && id <= 52012) ||
        (id >= 52100 && id <= 52103) || (id >= 52110 && id <= 52112) ||
        (id >= 52200 && id <= 52203) || (id >= 52210 && id <= 52212) ||
        (id >= 52400 && id <= 52403) || (id >= 52410 && id <= 52412) ||
        (id >= 52500 && id <= 52503) || (id >= 52510 && id <= 52512) ||
        (id >= 52700 && id <= 52703) || (id >= 52710 && id <= 52712)) {
        sNetStatus.errorTextKey = 0xea344d7f;
        return;
    }
    if ((id >= 20000 && id <= 20999) || (id >= 52000 && id <= 52099) ||
        (id >= 52100 && id <= 52199) || (id >= 52200 && id <= 52299) ||
        (id >= 52300 && id <= 52399) || (id >= 53000 && id <= 53099) ||
        (id >= 53100 && id <= 53199) || (id >= 53200 && id <= 53299)) {
        sNetStatus.errorTextKey = 0xa8a916ba;
        return;
    }
    if (id >= 51200 && id <= 51299) {
        sNetStatus.errorTextKey = 0x679b8de6;
        return;
    }
    if (id >= 50000 && id <= 50099) {
        sNetStatus.errorTextKey = 0x07e69a6a;
        return;
    }
    if ((id >= 51000 && id <= 51099) || (id >= 51100 && id <= 51199) || (id >= 51300 && id <= 51399)) {
        sNetStatus.errorTextKey = 0xb1197d8f;
        return;
    }
    if ((id >= 24000 && id <= 24999) || (id >= 25000 && id <= 25999) ||
        (id >= 31000 && id <= 31999) || (id >= 54000 && id <= 54999) ||
        (id >= 60000 && id <= 99999)) {
        sNetStatus.isMatchError = 1;
        if (mode == 7) {
            sNetStatus.errorTextKey = 0x22cd4192;
            sNetStatus.isMatchError = 0;
            return;
        }
        if (id >= 31000 && id <= 31999) {
            sNetStatus.errorTextKey = 0x051c4ff2;
            return;
        }
        sNetStatus.errorTextKey = 0x9c0be560;
        return;
    }
    sNetStatus.errorTextKey = 0x9c0be560;
}

s32 NetStatus_GetErrorCode(void) {
    return *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x14);
}

s32 NetStatus_GetErrorType(void) {
    return *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x4);
}

s32 NetStatus_IsMatchError(void) {
    return *(u8 *)((u8 *)&sNetStatus);
}

s32 NetStatus_GetErrorTextKey(void) {
    return *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x18);
}

BOOL NetStatus_IsConnectionLostError(void) {
    switch ((*(UnkStruct_020403e4 *)&sNetStatus).f4) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    default:
        return FALSE;
    case 6:
    case 7:
        return TRUE;
    }
}

void NetStatus_SetErrorText(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x4) = 2;
    *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x18) = p0;
    *(u32 *)((u8 *)((u8 *)&sNetStatus) + 0x14) = -1;
}

#pragma thumb reset

