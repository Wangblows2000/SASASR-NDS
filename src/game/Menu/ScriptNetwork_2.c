#include <nitro/types.h>
#include "game/Menu/ScriptNetwork.h"
#include "engine/Script/ScriptVm.h"
#include "game/Menu/FrontEnd.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/WfcLink.h"
#include "game/Race/GameMode.h"
#include "game/Save/GameData.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/friend/dwc_friend.h"

typedef struct UnkEnt_02050c7c UnkEnt_02050c7c;
typedef struct UnkEnt_02050cb8 UnkEnt_02050cb8;
typedef struct UnkStr_02050c7c UnkStr_02050c7c;
typedef struct UnkStruct_02044328_WfcLink_GetFriendPlayerCount UnkStruct_02044328_WfcLink_GetFriendPlayerCount;

struct UnkEnt_02050c7c {
    u8 pad0[8];
    u8 name[10];
    u8 pad12[2];
};

struct UnkStr_02050c7c {
    u8 pad0[8];
    u8 *f8;
};

struct UnkEnt_02050cb8 {
    u8 pad0[8];
    char name[12];
};

#pragma thumb on
void ScriptNet_CopyFriendName(void *unused, UnkReq_02050c7c *o)
{
    UnkStr_02050c7c *s;
    u8 k;
    UnkEnt_02050c7c *e;
    e = (UnkEnt_02050c7c *)((*(u8 * *)&gGameData) + 0x5cc) + o->fc[0];
    s = (UnkStr_02050c7c *)(*(s32 **)((u8 *)o + 0xc))[1];
    for (k = 0; k < 10; k++)
        s->f8[k] = e->name[k];
    s->f8[10] = 0;
}

void ScriptNet_GetFriendName(void *unused, UnkReq_02050cb8 *o)
{
    UnkEnt_02050cb8 *e = (UnkEnt_02050cb8 *)((*(u8 * *)&gGameData) + 0x5cc) + o->fc[0];
    if (e != 0)
        ScriptVariant_SetRefString(o->f14, (s32)((void * (*)(const char *))VMRefString_Create)(e->name));
    else
        ScriptVariant_SetRefString(o->f14, (s32)((void * (*)(const char *))VMRefString_Create)(data_021087f4));
}

void ScriptNet_GetFriendStatus(s32 p0, u8 *p1) {
    s32 t0 = NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c));
    if (t0 == 3) {
        s32 t1 = NetManager_GetWfcLink((u8 *)(*(u32 *)data_027e018c));
        if (t1 != 0) {
            s32 t2 = NetManager_GetWfcLink((u8 *)(*(u32 *)data_027e018c));
            s32 t3 = WfcLink_GetFriendStatus(t2, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), 0);
            ScriptVariant_SetInt(((u8 *)p1 + 0x14), t3);
            return;
        }
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

void ScriptNet_GetFriendGameStatus(void *unused, UnkReq_02050d48 *o)
{
    u16 v;
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 3 && NetManager_GetWfcLink((*(void * *)data_027e018c)) != 0) {
        WfcLink_GetFriendStatus(NetManager_GetWfcLink((*(void * *)data_027e018c)), o->fc[0], (u8 *)&v);
        ScriptVariant_SetInt(o->f14, v);
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}

void ScriptNet_GetFriendMaxPlayers(void *unused, UnkReq_02050d90 *o)
{
    u8 v;
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 3 && NetManager_GetWfcLink((*(void * *)data_027e018c)) != 0) {
        WfcLink_GetFriendPlayerCount((UnkStruct_02044328_WfcLink_GetFriendPlayerCount *)NetManager_GetWfcLink((*(void * *)data_027e018c)), o->fc[0], &v);
        ScriptVariant_SetInt(o->f14, v);
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}

void ScriptNet_GetFriendPlayerCount(void *unused, UnkReq_02050dd8 *o)
{
    u8 v;
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 3 && NetManager_GetWfcLink((*(void * *)data_027e018c)) != 0) {
        ScriptVariant_SetInt(o->f14, WfcLink_GetFriendPlayerCount((UnkStruct_02044328_WfcLink_GetFriendPlayerCount *)NetManager_GetWfcLink((*(void * *)data_027e018c)), o->fc[0], &v));
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}

void ScriptNet_GetFriendDataType(void *unused, UnkReq_02050e20 *o)
{
    DWCFriendData *e = (DWCFriendData *)((*(u8 * *)&gGameData) + 0x2ac) + o->fc[0];
    if (e != 0) {
        ScriptVariant_SetInt(o->f14, ((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(e));
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}

void ScriptNet_IsFriendConfirmed(s32 p0, u8 *p1) {
    s32 t0 = FriendRoster_IsFriendConfirmed((*(u32 *)((u8 *)&gGameData) + 0x26c), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_IsPlayerReady(void *unused, UnkReq_w14 *o)
{
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 1 || NetManager_GetLinkType((*(void * *)data_027e018c)) == 2 ||
        NetManager_GetLinkType((*(void * *)data_027e018c)) == 3) {
        ScriptVariant_SetInt(o->f14, ((UnkPlayer_w14 * (*)(void *, u32, s32))FrontEnd_GetPlayerData)(gFrontEnd, o->fc[0], 1)->fa_b0);
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}
#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_SetLocalPlayerReady(void *unused, UnkReq_w14 *o)
{
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 1 || NetManager_GetLinkType((*(void * *)data_027e018c)) == 2 ||
        NetManager_GetLinkType((*(void * *)data_027e018c)) == 3) {
        UnkPlayer_w14 *p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, NetSession_GetLocalPlayer(NetManager_GetSession((*(void * *)data_027e018c))), 1);
        if (o->fc[0] != 0)
            p->fa_b0 = 1;
        else
            p->fa_b0 = 0;
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}

void ScriptNet_SendHello(void)
{
    u8 buf[8];
    buf[0] = 3;
    buf[1] = NetSession_GetLocalPlayer(NetManager_GetSession((*(void * *)data_027e018c)));
    buf[2] = 'H';
    buf[3] = 'E';
    buf[4] = 'L';
    buf[5] = 'L';
    buf[6] = 'O';
    buf[7] = 0;
    NetManager_SendData((*(void * *)data_027e018c), (s32)buf, 8, -1);
}
#pragma thumb reset

