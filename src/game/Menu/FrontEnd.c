#include <nitro/types.h>
#include "game/Menu/FrontEnd.h"
#include "engine/Script/ScriptVm.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/FriendKeyExchange.h"
#include "game/Network/NetLink.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/WfcLink.h"
#include "game/Network/WirelessClientLink.h"
#include "game/Network/WirelessHostLink.h"
#include "game/Race/GameMode.h"
#include "game/Results/RaceResults.h"
#include "game/Save/GameData.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/Runtime/cplus/exception_support.h"

typedef struct UnkBuf_0204ab0c UnkBuf_0204ab0c;
typedef struct UnkChan_0204a364 UnkChan_0204a364;
typedef struct UnkEnt_0204a638 UnkEnt_0204a638;
typedef struct UnkEnt_0204a6e4 UnkEnt_0204a6e4;
typedef struct UnkEnt_0204ac08 UnkEnt_0204ac08;
typedef struct UnkObj_0206ceb4 UnkObj_0206ceb4;
typedef struct UnkStruct_0204a364 UnkStruct_0204a364;
typedef struct UnkThr_02043aec UnkThr_02043aec;

struct UnkEnt_0204ac08 { u32 f0; u32 f4[2]; };

struct UnkEnt_0204a638 { u32 f0; u32 f4; u8 *f8; };

struct UnkBuf_0204ab0c {
    u8 f0[8];
    u8 f8;
    u8 b9a : 2;
    u8 b9b : 1;
    u8 b9c : 5;
    u8 baa : 1;
    u8 bab : 1;
    u8 bac : 1;
    u8 bad : 1;
    u8 bae : 1;
    u8 baf : 1;
    u8 bag : 2;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 f10;
    u8 pad11[3];
    s32 f14;
};

struct UnkEnt_0204a6e4 {
    u16 f0;
    u8 pad2[0x14];
};

struct UnkChan_0204a364 {
    u8 id;
    u8 pad1[3];
    void *bufs[2];
};

struct UnkStruct_0204a364 {
    u8 pad0[0x91c];
    s32 f91c;
    UnkChan_0204a364 ch[4];
};

#pragma thumb on
void FrontEnd_OnNetMessage(void *o, FriendKeyMessage *m) {
    switch (m->type) {
    case 1:
        NetSession_OnTimedMessage((u8 *)NetManager_GetSession((*(void * *)data_027e018c)), (u8 *)m);
        break;
    case 2:
        FriendKeyExchange_OnMessage((UnkStruct_020414d4 *)(NetManager_GetSession((*(void * *)data_027e018c)) + 0x440), m);
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    }
}

void FrontEnd_OnPlayerDataReceived(u8 *p0, u8 *p1) {
    s32 t0 = *(u8 *)((u8 *)p1 + 0x4);
    if (t0 != 0) {
        if ((u32)t0 < (u32)2) {
            if ((u32)t0 < (u32)2) {
                MI_CpuCopy8(((u8 *)p1 + 0x5), (void *)*(u32 *)((u8 *)((s32)p0 + (t0 << 2)) + 0x4), 0x18);
                s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p1 + 0x4) << 2)) + 0x4) + 0x14);
                s32 t2 = RaceResults_GetWins((RaceResults *)*(u32 *)((u8 *)&gRaceResults), *(u8 *)p0);
                if (t1 != t2) {
                    RaceResults_SetWins((RaceResults *)*(u32 *)((u8 *)&gRaceResults), *(u8 *)p0, t1);
                }
            }
        }
    }
}

#pragma thumb reset

void *_Znam(u32 size);

#pragma thumb on

FrontEnd *FrontEnd_ctor(FrontEnd *o) {
    u32 i;
    s32 j;
    s32 k;

    __cxa_vec_ctor((char *)o->posted, 16, sizeof(FrontEndEvent), ((void (*)(void *))FrontEndEvent_ctor), ((void (*)(void *))FrontEndEvent_dtor));
    __cxa_vec_ctor((char *)o->events, 16, sizeof(FrontEndEvent), ((void (*)(void *))FrontEndEvent_ctor), ((void (*)(void *))FrontEndEvent_dtor));
    o->sendBuffer = 1;
    for (i = 0; i < 4; i++) {
        o->players[i].id = i;
        o->players[i].buffers[0] = NULL;
        for (k = 1; k < 2; k++) {
            o->players[i].buffers[k] = _Znam(0x18);
            MI_CpuFill8(o->players[i].buffers[k], 0, 4);
        }
        NetSession_SetPlayerDataCallback(NetManager_GetSession((*(void * *)data_027e018c)), i, (s32)&o->players[i], (s32)((void (*)(void))FrontEnd_OnPlayerDataReceived));
    }
    o->hostCount = 0;
    o->unk_784 = 1;
    o->gameInfoDirty = 0;
    o->postedCount = 0;
    for (j = 0; j < 16; j++) {
        /* the u32 cast keeps the two slot addresses from being shared */
        o->posted[(u32)j].key = 0;
        ScriptVariant_Assign(((u8 *)&o->posted[j].value), ((u8 *)&kScriptNil));
        o->events[j].key = 0;
        ScriptVariant_Assign(((u8 *)&o->events[j].value), ((u8 *)&kScriptNil));
    }
    NetSession_SetMessageCallback(NetManager_GetSession((*(void * *)data_027e018c)), 0, (s32)((void (*)(void))FrontEnd_OnNetMessage));
    o->serverRefreshFrame = *(u32 *)0x02fffc3c;
    o->clearEvents = 1;
    return o;
}

void FrontEndEvent_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

s32 FrontEndEvent_dtor(s32 p0) {
    ScriptVariant_dtor((s32)((u8 *)p0 + 0x4));
    return (s32)p0;
}

void _ZdaPv(void *);
UnkStruct_0204a2fc *FrontEnd_dtor(UnkStruct_0204a2fc *o) {
    u32 i;
    for (i = 0; i < 4; i++) {
        _ZdaPv(o->ents[i].f8);
        NetSession_ReplacePlayerDataCallback((UnkStruct_02042734 *)NetManager_GetSession((*(void * *)data_027e018c)), (u32)&o->ents[i], 0, 0);
    }
    __cxa_vec_cleanup((char *)o->arr1, 0x10, 0xc, ((void (*)(void *))FrontEndEvent_dtor));
    __cxa_vec_cleanup((char *)o->arr0, 0x10, 0xc, ((void (*)(void *))FrontEndEvent_dtor));
    return o;
}

void FrontEnd_UpdateNetwork(void *o) {
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 3) {
        if (((BOOL (*)(void *))WfcLink_ConsumeUserDataDirty)((void *)NetManager_GetWfcLink((*(void * *)data_027e018c)))) {
            GameData_SetLicenseDataDirty((*(u8 * *)&gGameData));
            GameData_SetWfcDataDirty((s32)(*(u8 * *)&gGameData));
            FriendRoster_UpdateFriendKey((FriendRoster *)((*(u8 * *)&gGameData) + 0x26c));
        }
        if (WfcLink_ConsumeFriendsChanged(NetManager_GetWfcLink((*(void * *)data_027e018c)))) {
            GameData_SetLicenseDataDirty((*(u8 * *)&gGameData));
            GameData_SetWfcDataDirty((s32)(*(u8 * *)&gGameData));
        }
    }
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) != 0) {
        FrontEnd_UpdateSync(o);
        NetSession_GetRemotePlayerMask((u8 *)NetManager_GetSession((*(void * *)data_027e018c)));
        if (NetSession_IsJoined(NetManager_GetSession((*(void * *)data_027e018c)))) {
            u32 n = NetSession_GetLocalPlayer(NetManager_GetSession((*(void * *)data_027e018c)));
            u8 *buf = (u8 *)NetSession_GetPlayerData(NetManager_GetSession((*(void * *)data_027e018c)), n);
            UnkStruct_0204a364 *g = (*(UnkStruct_0204a364 * *)&gFrontEnd);
            if (n < 4) {
                *buf++ = g->f91c;
                MI_CpuCopy8(g->ch[n].bufs[g->f91c], buf, 0x18);
                g->f91c++;
                if (g->f91c >= 2) {
                    g->f91c = 1;
                }
            }
        }
    }
}

void FrontEnd_UpdateNetGames(FrontEnd *o) {
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 1) {
        FrontEnd_UpdateHostGameInfo(o);
    } else if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 2) {
        FrontEnd_UpdateHostList(o);
    } else if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 3) {
        if (*(u32 *)0x02fffc3c > o->serverRefreshFrame + 0x708) {
            WfcLink_RequestUpdateServers((UnkThr_02043aec *)NetManager_GetWfcLink((*(void * *)data_027e018c)));
            o->serverRefreshFrame = *(u32 *)0x02fffc3c;
        }
        WfcLink_UpdateOwnStatus((WfcLink *)NetManager_GetWfcLink((*(void * *)data_027e018c)));
    }
}

s32 FrontEnd_GetHostGameInfo(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return ((s32)((u8 *)p0 + 0xc) + ((s32)p1 * 0x78));
    }
    return 0;
}

s32 FrontEnd_GetHostId(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 * 0x78)) + 0x4);
    }
    return 0;
}

s32 FrontEnd_IsHostEntryClosed(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return *(u8 *)((u8 *)((s32)p0 + ((s32)p1 * 0x78)) + 0x9);
    }
    return 0;
}

void FrontEnd_ConnectToHost(UnkStruct_0204a4f4 *o, s32 x) {
    void *n;
    u32 i;
    n = (void *)NetManager_GetClientLink((*(void * *)data_027e018c));
    if (n != NULL && NetLink_GetState(n) == 2) {
        o->f91c = 1;
        for (i = 0; i < 4; i++) {
            o->ents[i].f4 = 0;
            MI_CpuFill8(o->ents[i].f8, 0, 4);
        }
        WirelessClientLink_RequestConnect(NetManager_GetClientLink((*(void * *)data_027e018c)), x);
    }
}

s32 FrontEnd_IsLocalPlayerJoined(void) {
    s32 t0 = NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    if (t0 != 0) {
        NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
        s32 t1 = ((s32 (*)())NetSession_IsJoined)();
        return t1;
    }
    return 0;
}

void FrontEnd_SetSyncState(s32 p0, s32 p1) {
    NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    s32 t0 = ((s32 (*)())NetSession_GetLocalPlayer)();
    s32 v1;
    if ((u32)t0 < (u32)4) {
        v1 = *(u32 *)((u8 *)((s32)p0 + (t0 * 0xc)) + 0x928);
    } else {
        v1 = 0;
    }
    *(u8 *)((u8 *)v1 + t0) = (0x7f & (s32)p1);
    *(u8 *)((u8 *)v1 + 0x4) = 0;
    *(u8 *)((u8 *)p0 + 0x794) = 0;
    *(u32 *)((u8 *)p0 + 0x790) = 0;
}

s32 FrontEnd_GetSyncState(s32 p0) {
    NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    s32 t0 = ((s32 (*)())NetSession_GetLocalPlayer)();
    s32 v1;
    if ((u32)t0 < (u32)4) {
        v1 = *(u32 *)((u8 *)((s32)p0 + (t0 * 0xc)) + 0x928);
    } else {
        v1 = 0;
    }
    return (0x7f & *(u8 *)((u8 *)v1 + t0));
}

s32 FrontEnd_GetPlayerSyncState(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    s32 t1 = NetSession_IsPlayerActive(t0, p1);
    if (t1 != 0) {
        s32 v2 = t1;
        if ((u32)(s32)p1 < (u32)4) {
            v2 = *(u32 *)((u8 *)((s32)p0 + ((s32)p1 * 0xc)) + 0x928);
        } else {
            v2 = 0;
        }
        return (0x7f & *(u8 *)((u8 *)v2 + (s32)p1));
    }
    return 0;
}

s32 FrontEnd_IsSynced(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x794);
}

static inline u8 *GetBuf_0204a638(FrontEnd *o, u32 i) {
    return i < 4 ? ((UnkEnt_0204a638 *)&o->players)[i].f8 : NULL;
}
static inline s32 GetVal_0204a638(FrontEnd *o, u32 i) {
    if (NetSession_IsPlayerActive(NetManager_GetSession((*(void * *)data_027e018c)), i)) {
        u8 *p = GetBuf_0204a638(o, i); return p[i] & 0x7f;
    }
    return 0;
}
BOOL FrontEnd_HaveOthersReachedSyncState(FrontEnd *o) {
    u32 me;
    s32 mine;
    s32 cnt;
    u32 i;
    me = NetSession_GetLocalPlayer(NetManager_GetSession((*(void * *)data_027e018c)));
    mine = GetVal_0204a638(o, me);
    cnt = 0;
    for (i = 0; i < 4; i++) {
        if (i != me && NetSession_IsPlayerActive(NetManager_GetSession((*(void * *)data_027e018c)), i)) {
            if (GetVal_0204a638(o, i) < mine) {
                return FALSE;
            }
            cnt++;
        }
    }
    return cnt > 0;
}

void FrontEnd_UpdateHostGameInfo(FrontEnd *o) {
    BOOL changed;
    UnkEnt_0204a6e4 *tab;
    u32 i;
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) != 1) {
        return;
    }
    changed = FALSE;
    if (((u8 * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c)) == 0) {
        return;
    }
    tab = (UnkEnt_0204a6e4 *)WirelessHostLink_GetGameInfo((s32)((u8 * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c)));
    for (i = 0; i < 4; i++) {
        if (NetSession_IsPlayerActive(NetManager_GetSession((*(void * *)data_027e018c)), i) == 0) {
            if (tab[i].f0 != 0) {
                tab[i].f0 = 0;
                changed = TRUE;
            }
        } else if (tab[i].f0 == 0) {
            u16 *src = (u16 *)NetSession_GetPlayerName(NetManager_GetSession((*(void * *)data_027e018c)), i);
            if (*src != 0) {
                MI_CpuCopy8(src, &tab[i], 0x16);
                changed = TRUE;
            }
        }
    }
    if (o->unk_78c) {
        *(u16 *)((u8 *)tab + 0x5a) = 4;
        changed = TRUE;
        o->unk_78c = 0;
    }
    if (changed) {
        o->gameInfoDirty = 1;
    }
    if (o->gameInfoDirty) {
        BOOL idle = ((u8 * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c))[0x31d1] == 0;
        if (idle) {
            WirelessHostLink_RequestUpdateGameInfo((s32)((u8 * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c)));
            o->gameInfoDirty = 0;
        }
    }
}

void FrontEnd_UpdateHostList(FrontEnd *o) {
    u32 a;
    u8 b;
    FrontEndHost *e;
    NetGameInfo *s;
    void *n;
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 2) {
        n = (void *)NetManager_GetClientLink((*(void * *)data_027e018c));
        if (n != NULL && NetLink_GetState(n) == 2) {
            o->hostCount = 0;
            e = o->hosts;
            s = &e->gameInfo;
            e->id = 0;
            if (WirelessClientLink_GetFirstHost((WirelessClientLink *)NetManager_GetClientLink((*(void * *)data_027e018c)), &a, s, &e->id, &e->isEntryClosed, &b)) {
                do {
                    if (s->players[0].name[0] != 0 && e->id != 0 && b == 0 && e->isEntryClosed == 0 && !(s->flags & 1)) {
                        o->hostCount++;
                        e++;
                        s = &e->gameInfo;
                        e->id = 0;
                        e->gameInfo.players[0].name[0] = 0;
                    }
                } while (WirelessClientLink_GetNextHost((WirelessClientLink *)NetManager_GetClientLink((*(void * *)data_027e018c)), &a, s, &e->id, &e->isEntryClosed, &b) && o->hostCount < 16);
            }
        }
    }
}

static inline u8 *Slot_0204a880(FrontEnd *o, u32 i) {
    if (i < 4) {
        return (u8 *)o->players[i].buffers[1];
    } else {
        return 0;
    }
}

static inline u32 Val_0204a880(FrontEnd *o, u32 i) {
    if (NetSession_IsPlayerActive(NetManager_GetSession((*(void * *)data_027e018c)), i)) {
        return Slot_0204a880(o, i)[i] & 0x7f;
    } else {
        return 0;
    }
}

void FrontEnd_UpdateSync(FrontEnd *o) {
    u32 me = NetSession_GetLocalPlayer(NetManager_GetSession((*(void * *)data_027e018c)));
    u32 v = Val_0204a880(o, me);
    BOOL same = TRUE;
    s32 cnt = 0;
    u8 *mine;
    u32 mask;
    u32 i;
    u32 t;

    for (i = 0; i < 4; i++) {
        if (i != me && NetSession_IsPlayerActive(NetManager_GetSession((*(void * *)data_027e018c)), i)) {
            cnt++;
            if (v != Val_0204a880(o, i)) {
                same = FALSE;
                break;
            }
        }
    }
    mine = Slot_0204a880(o, me);
    mine[4] |= (u8)(((cnt != 0 && same) ? 1 : 0) << me);
    for (i = 0; i < 4; i++) {
        if (i != me && NetSession_IsPlayerActive(NetManager_GetSession((*(void * *)data_027e018c)), i)) {
            u8 *s = Slot_0204a880(o, i);
            if (v == (s[i] & 0x7f) && ((s[4] >> i) & 1)) {
                mine[4] |= (u8)(1 << i);
            }
        }
    }
    mask = NetSession_GetPlayerMask(NetManager_GetSession((*(void * *)data_027e018c)));
    for (i = 0; i < 4; i++) {
        if ((1 << i) & mask) {
            u8 *s = Slot_0204a880(o, i);
            if (v == (s[i] & 0x7f)) {
                o->syncedMask |= ((s[4] & mask) == mask ? 1 : 0) << i;
            }
        }
    }
    t = (o->syncedMask & mask) == mask ? 1 : 0;
    v |= t << 7;
    mine[me] = v;
    o->isSynced = t;
    for (i = 0; i < 4; i++) {
        if (i != me && NetSession_IsPlayerActive(NetManager_GetSession((*(void * *)data_027e018c)), i)) {
            u8 *s = Slot_0204a880(o, i);
            mine[i] = s[i];
            if (v != s[me]) {
                o->isSynced = 0;
            }
        }
    }
}

void FrontEnd_DeliverEvents(FrontEnd *o) {
    u32 i;
    u32 j;
    i = 0;
    for (j = 0; j < o->postedCount; j++) {
        for (; i < 16; i++) {
            if (o->events[i].key == 0) {
                o->events[i].key = o->posted[j].key;
                ScriptVariant_Assign(((u8 *)&o->events[i].value), ((u8 *)&o->posted[j].value));
                break;
            }
        }
        o->posted[j].key = 0;
        ScriptVariant_Assign(((u8 *)&o->posted[j].value), ((u8 *)&kScriptNil));
    }
    o->postedCount = 0;
}
#pragma thumb reset

static inline UnkBuf_0204ab0c *w56_getbuf(FrontEnd *o, u32 i) {
    if (i < 4) {
        return (UnkBuf_0204ab0c *)o->players[i].buffers[1];
    }
    return 0;
}

#pragma thumb on
void FrontEnd_ResetPlayers(FrontEnd *o) {
    u32 i;
    for (i = 0; i < 4; i++) {
        volatile UnkBuf_0204ab0c *b = w56_getbuf(o, i);
        if (b != 0) {
            b->f0[0] = 0;
            b->f0[1] = 0;
            b->f0[2] = 0;
            b->f0[3] = 0;
            b->f0[4] = 0;
            b->f0[5] = 0;
            b->f0[6] = 0;
            b->f0[7] = 0;
            b->f8 = 3;
            b->b9a = 0;
            b->b9b = 0;
            b->b9c = 0;
            b->baa = 0;
            b->bab = 0;
            b->bac = 0;
            b->bad = 0;
            b->bae = 0;
            b->baf = 0;
            b->bag = 0;
            b->fb = 0;
            b->fc = 0;
            b->fd = 0;
            b->fe = 0;
            b->ff = 0;
            b->f10 = 0;
            b->f14 = 0;
            b->bag = ((u8 * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c))[0x46c];
            b->f14 = RaceResults_GetWins(gRaceResults, i);
        }
    }
}

u32 FrontEnd_GetPlayerData(FrontEnd *o, u32 i, u32 j) {
    if (i < 4 && j < 2) {
        return ((UnkEnt_0204ac08 *)&o->players)[i].f4[j];
    }
    return 0;
}

void FrontEnd_SetClearEvents(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x795) = p1;
}

s32 FrontEnd_ShouldClearEvents(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x795);
}

void FrontEnd_ClearEvents(FrontEnd *o) {
    s32 i;
    for (i = 0; i < 16; i++) {
        FrontEndEvent *e = &o->events[i];
        if (e->key != 0) {
            e->key = 0;
            ScriptVariant_Assign(((u8 *)&e->value), ((u8 *)&kScriptNil));
        }
    }
}

s32 FrontEnd_PostEvent(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x798);
    if ((u32)t0 < (u32)0x10) {
        *(u32 *)((u8 *)((s32)p0 + (0xc * t0)) + 0x79c) = p1;
        ScriptVariant_Assign((u8 *)((s32)((u8 *)p0 + 0x7a0) + (0xc * *(u32 *)((u8 *)p0 + 0x798))), (u8 *)p2);
        *(u32 *)((u8 *)p0 + 0x798) = (*(u32 *)((u8 *)p0 + 0x798) + 0x1);
        return 1;
    }
    return 0;
}

BOOL FrontEnd_GetEvents(FrontEnd *o, ScriptVariant *out) {
    BOOL ret;
    s32 cnt;
    s32 i;
    ret = FALSE;
    cnt = 0;
    for (i = 0; i < 16; i++) {
        if (o->events[i].key != 0) {
            cnt++;
        }
    }
    if (cnt != 0) {
        ScriptVariant obj;
        ScriptVariant t1;
        ScriptVariant t2;
        s32 k;
        k = 0;
        obj.value = 0;
        obj.type = 0;
        ScriptArrayType_CreateArray((UnkObj_0206ceb4 *)((u8 *)&gScriptArrayType), &obj, cnt * 5);
        for (i = 0; i < 16; i++) {
            FrontEndEvent *e = &o->events[i];
            if (e->key != 0) {
                t1.value = e->key;
                t1.type = 3;
                ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&obj, k, (s32)&t1);
                ScriptVariant_dtor((s32)&t1);
                ScriptVariant_ctorCopy(&t2, &e->value);
                ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&obj, k + 1, (s32)&t2);
                ScriptVariant_dtor((s32)&t2);
                k += 2;
            }
        }
        ScriptVariant_Assign((u8 *)out, (u8 *)&obj);
        ret = TRUE;
        ScriptVariant_dtor((s32)&obj);
    }
    return ret;
}
#pragma thumb reset

