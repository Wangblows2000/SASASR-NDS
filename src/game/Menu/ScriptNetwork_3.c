#include <nitro/types.h>
#include "game/Menu/ScriptNetwork.h"
#include "engine/Core/Lookup2Hash.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Script/ScriptHeap.h"
#include "engine/Script/ScriptVm.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/MultibootParent.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/SingleCardRace.h"
#include "game/Network/WfcLink.h"
#include "game/Network/WfsShare.h"
#include "game/Network/WirelessHostLink.h"
#include "game/Race/GameMode.h"
#include "game/Results/RaceResults.h"
#include "game/Save/GameData.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/wm/wm_sync.h"

typedef struct UnkBuf_020516d0 UnkBuf_020516d0;
typedef struct UnkCfg_020517d8 UnkCfg_020517d8;
typedef struct UnkDst_020516d0 UnkDst_020516d0;
typedef struct UnkG_0205110c UnkG_0205110c;
typedef struct UnkG_02051358 UnkG_02051358;
typedef struct UnkG_020513d8 UnkG_020513d8;
typedef struct UnkG_02051418 UnkG_02051418;
typedef struct UnkG_02051944 UnkG_02051944;
typedef struct UnkG_020519a8 UnkG_020519a8;
typedef struct UnkMgr_w11 UnkMgr_w11;
typedef struct UnkName_020516d0 UnkName_020516d0;
typedef struct UnkObj_0205110c UnkObj_0205110c;
typedef struct UnkObj_020513d8 UnkObj_020513d8;
typedef struct UnkObj_02051418 UnkObj_02051418;
typedef struct UnkObj_02051944 UnkObj_02051944;
typedef struct UnkObj_020519a8 UnkObj_020519a8;

struct UnkObj_02051418 {
    u8 pad0[0x1328];
    u32 f1328;
};

struct UnkG_02051418 {
    u32 f0;
    UnkObj_02051418 *f4;
};

struct UnkObj_0205110c {
    u8 pad0[0x1309];
    u8 f1309;
    u8 pad130a[0x1330 - 0x130a];
    s32 f1330;
};

struct UnkG_0205110c {
    u32 f0;
    UnkObj_0205110c *f4;
};

struct UnkObj_020513d8 {
    u8 pad0[0x1300];
    s32 f1300;
    u8 pad1304[0x30];
    u8 f1334[3];
};

struct UnkG_020513d8 {
    u32 f0;
    UnkObj_020513d8 *f4;
};

struct UnkObj_020519a8 {
    u8 pad0[0x1335];
    u8 f1335;
};

struct UnkG_020519a8 {
    u32 f0;
    UnkObj_020519a8 *f4;
};

struct UnkName_020516d0 {
    u8 b[0x14];
};

struct UnkBuf_020516d0 {
    UnkName_020516d0 n;
    u16 term;
};

struct UnkDst_020516d0 {
    u8 pad0[8];
    char *f8;
};

struct UnkObj_02051944 {
    u8 pad0[0x1335];
    u8 f1335;
    u8 pad1336[0x1344 - 0x1336];
    u32 f1344;
};

struct UnkG_02051944 {
    u32 f0;
    UnkObj_02051944 *f4;
};

struct UnkG_02051358 {
    u32 f0;
    Leaderboards *f4;
};

struct UnkCfg_020517d8 {
    u8 pad0[0x58];
    u16 f58;
    u8 pad5a[2];
    u8 a : 4;
    u8 b : 4;
    u8 c : 4;
    u8 d : 4;
};

#pragma thumb on
void ScriptNet_DestroyLeaderboards(void *unused, UnkReq_0205110c *o)
{
    UnkObj_0205110c *obj = (*(UnkG_0205110c *)gLeaderboardTimes).f4;
    if (obj != 0) {
        if (NetManager_GetWfcLink((*(void * *)data_027e018c)) != 0) {
            if (WfcLink_IsRankingReady(NetManager_GetWfcLink((*(void * *)data_027e018c))))
                WfcLink_RequestRankingShutdown(NetManager_GetWfcLink((*(void * *)data_027e018c)));
            obj->f1330 = 2;
        } else {
            obj->f1330 = 0;
        }
        obj->f1309 = 0;
        ScriptHeap_Free((s32)(*(UnkG_0205110c *)gLeaderboardTimes).f4);
        (*(UnkG_0205110c *)gLeaderboardTimes).f4 = 0;
        ScriptVariant_SetInt(o->f14, 1);
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}
#pragma thumb reset

static inline BOOL Has_02051180(u8 i)
{
    u8 *q;
    if (i >= 0x18)
        return FALSE;
    q = (*(u8 * *)&gGameData) + 0x126;
    if (q == 0)
        return FALSE;
    if (SaveData_GetBit((*(u8 * *)&gGameData) + 0x174, i, q + 0x48))
        return TRUE;
    return FALSE;
}

#pragma thumb on
void ScriptNet_GetPendingUploadCount(void *unused, u8 *o)
{
    u8 i;
    u8 n = 0;
    for (i = 0; i < 0x18; i++) {
        if (Has_02051180(i))
            n++;
    }
    ScriptVariant_SetInt(o + 0x14, n);
}

void ScriptNet_GetLeaderboardTrack(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 == 0) {
        ((s32 (*)())ScriptVariant_SetInt)(((u8 *)p1 + 0x14), 0, t0);
        return;
    }
    ((s32 (*)())ScriptVariant_SetInt)(((u8 *)p1 + 0x14), *(u8 *)((u8 *)t0 + 0x1308));
}

void ScriptNet_GetLeaderboardEntryRank(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 == 0) {
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
        return;
    }
    s32 t1 = (s32)Leaderboards_GetEntryRankText((Leaderboards *)t0, ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    if (t1 != 0) {
        s32 t2 = *(s8 *)((u8 *)t1 + 0);
        if (t2 != 0) {
            s32 t3 = ((s32 (*)())VMRefString_Create)(t1, t2);
            ScriptVariant_SetRefString(((u8 *)p1 + 0x14), t3);
            return;
        }
        ScriptVariant_Assign(((u8 *)p1 + 0x14), ((u8 *)&kScriptNil));
        return;
    }
    ScriptVariant_Assign(((u8 *)p1 + 0x14), ((u8 *)&kScriptNil));
}

void ScriptNet_GetLeaderboardEntryName(s32 p0, u8 *p1) {
    s32 t0 = (s32)Leaderboards_GetEntryName((Leaderboards *)*(u32 *)((u8 *)gLeaderboardTimes + 0x4), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    if (t0 != 0) {
        s32 t1 = *(s8 *)((u8 *)t0 + 0);
        if (t1 != 0) {
            s32 t2 = ((s32 (*)())VMRefString_Create)(t0, t1);
            ScriptVariant_SetRefString(((u8 *)p1 + 0x14), t2);
            return;
        }
        ScriptVariant_Assign(((u8 *)p1 + 0x14), ((u8 *)&kScriptNil));
        return;
    }
    ScriptVariant_Assign(((u8 *)p1 + 0x14), ((u8 *)&kScriptNil));
}

void ScriptNet_GetLeaderboardEntryCharacter(s32 p0, u8 *p1) {
    s32 t0 = Leaderboards_GetEntryCharacter((Leaderboards *)*(u32 *)((u8 *)gLeaderboardTimes + 0x4), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_GetLeaderboardEntryTime(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 != 0) {
        s32 t1 = (s32)Leaderboards_GetEntryTimeText((Leaderboards *)t0, ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
        if (t1 != 0) {
            s32 t2 = *(s8 *)((u8 *)t1 + 0);
            if (t2 != 0) {
                s32 t3 = ((s32 (*)())VMRefString_Create)(t1, t2);
                ScriptVariant_SetRefString(((u8 *)p1 + 0x14), t3);
                return;
            }
            ScriptVariant_Assign(((u8 *)p1 + 0x14), ((u8 *)&kScriptNil));
            return;
        }
        ScriptVariant_Assign(((u8 *)p1 + 0x14), ((u8 *)&kScriptNil));
    }
}

void ScriptNet_GetLeaderboardEntryLastUpdate(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 != 0) {
        s32 t1 = Leaderboards_GetEntryLastUpdate((Leaderboards *)t0, ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
        ScriptVariant_SetUlong(((u8 *)p1 + 0x14), t1);
    }
}

#pragma thumb reset

static inline s32 Update_02051358(Leaderboards *obj) {
    obj->type = Leaderboards_GetNextType((UnkStruct_0204e3c0 *)obj);
    return obj->type;
}

#pragma opt_propagation off
#pragma thumb on

void ScriptNet_NextLeaderboardType(void *unused, UnkReq_02051358 *o) {
    Leaderboards *obj = (*(UnkG_02051358 *)gLeaderboardTimes).f4;
    if (obj != 0) {
        ScriptVariant_SetInt(o->f14, Update_02051358(obj));
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

void ScriptNet_GetLeaderboardType(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 != 0) {
        ((s32 (*)())ScriptVariant_SetInt)(((u8 *)p1 + 0x14), *(u32 *)((u8 *)t0 + 0x1300), *(u32 *)((u8 *)t0 + 0x1300));
    }
}

void ScriptNet_GetNextLeaderboardType(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 != 0) {
        s32 t1 = Leaderboards_GetNextType((UnkStruct_0204e3c0 *)t0);
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), t1);
        return;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

void ScriptNet_GetLeaderboardEntryCount(void *unused, UnkReq_020513d8 *o)
{
    UnkObj_020513d8 *obj = (*(UnkG_020513d8 *)gLeaderboardTimes).f4;
    if (obj != 0) {
        s32 i = obj->f1300;
        s32 v;
        if (i >= 3 || i < 0)
            v = 0;
        else
            v = obj->f1334[i];
        ScriptVariant_SetInt(o->f14, v);
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}
#pragma thumb reset

static inline BOOL All_02051418(UnkObj_02051418 *obj)
{
    u32 i;
    for (i = 0; i < 3; i++) {
        if ((obj->f1328 & (1 << i)) == 0)
            return TRUE;
    }
    return FALSE;
}

#pragma thumb on
void ScriptNet_AreAllLeaderboardsEmpty(void *unused, UnkReq_02051418 *o)
{
    UnkObj_02051418 *obj = (*(UnkG_02051418 *)gLeaderboardTimes).f4;
    if (obj != 0) {
        ScriptVariant_SetInt(o->f14, All_02051418(obj) ? FALSE : TRUE);
        return;
    }
    ScriptVariant_SetInt(o->f14, 1);
}

void ScriptNet_StartSingleCardHost(void)
{
    u16 title[0x31];
    u16 body[0x60];
    u16 *name = (u16 *)NetSession_GetLocalName(NetManager_GetSession((*(void * *)data_027e018c)));
    const char *s;
    s32 n = 0;
    void *w;
    const u16 *p = name;
    while (*p++ != 0)
        n++;
    s = (const char *)UiSceneManager_GetString(((u8 *)&gUiSceneManager), 0xdf93125b, 0x6856a5bb);
    if (s == 0)
        s = data_021087f8;
    Text_ExpandUtf8(s, &title[1], 0x30);
    s = (const char *)UiSceneManager_GetString(((u8 *)&gUiSceneManager), 0xdf93125b, 0x400b988c);
    if (s == 0)
        s = data_0210880c;
    Text_ExpandUtf8(s, body, 0x60);
    NetSession_Reset((u8 *)NetManager_GetSession((*(void * *)data_027e018c)));
    NetManager_StartMultibootHost((*(void * *)data_027e018c));
    w = (void *)NetManager_GetMultibootParent((*(void * *)data_027e018c));
    ((void (*)(void *, u32, u32, u16 *, u16 *, u16 *, s32))MultibootParent_Init)(w, 0x008002d2, WM_GetNextTgid(), &title[1], body, name, n);
    WirelessHostLink_RequestSetMpFrequency(NetManager_GetHostLink((*(void * *)data_027e018c)), 0);
}

void ScriptNet_StopSingleCardHost(void) {
    NetManager_Stop((u8 *)(*(u32 *)data_027e018c));
    NetManager_IsStopped((UnkMgr_w11 *)(*(u32 *)data_027e018c), 1);
}

void ScriptNet_UpdateSingleCardHost(void *unused, UnkArg_02051538 *arg)
{
    u16 title[0x31];
    u16 body[0x60];
    ScriptVariant_SetInt(arg->f14, 1);
    if (NetManager_GetLinkState((*(void * *)data_027e018c)) != 10) {
        return;
    }
    if (NetManager_GetMultibootParent((*(void * *)data_027e018c)) == 0) {
        return;
    }
    if (MultibootParent_GetState((u8 *)NetManager_GetMultibootParent((*(void * *)data_027e018c))) == 0) {
        u16 *name = (u16 *)NetSession_GetLocalName(NetManager_GetSession((*(void * *)data_027e018c)));
        const char *s;
        s32 n = 0;
        void *w;
        const u16 *p = name;
        while (*p++ != 0)
            n++;
        s = ((const char * (*)(void *, u32, u32))UiSceneManager_GetString)(((u8 *)&gUiSceneManager), 0xdf93125b, 0x6856a5bb);
        if (s == 0)
            s = data_021087f8;
        ((u32 (*)(const char *, u16 *, u32))Text_ExpandUtf8)(s, &title[1], 0x30);
        s = ((const char * (*)(void *, u32, u32))UiSceneManager_GetString)(((u8 *)&gUiSceneManager), 0xdf93125b, 0x400b988c);
        if (s == 0)
            s = data_0210880c;
        ((u32 (*)(const char *, u16 *, u32))Text_ExpandUtf8)(s, body, 0x60);
        w = (void *)NetManager_GetMultibootParent((*(void * *)data_027e018c));
        ((void (*)(void *, u32, u32, u16 *, u16 *, u16 *, s32))MultibootParent_Init)(w, 0x008002d2, ((u32 (*)(void))WM_GetNextTgid)(), &title[1], body, name, n);
    } else {
        u8 *o = (u8 *)NetManager_GetHostLink((*(void * *)data_027e018c));
        if (!MultibootParent_Update((MultibootParent *)NetManager_GetMultibootParent((*(void * *)data_027e018c)), *(u32 *)(o + 0x31b0))) {
            NetManager_Stop((*(void * *)data_027e018c));
            ScriptVariant_SetInt(arg->f14, 0);
        }
        if (MultibootParent_GetState((u8 *)NetManager_GetMultibootParent((*(void * *)data_027e018c))) == 2) {
            s32 st = MultibootParent_GetChildState((UnkStruct_02040d84 *)NetManager_GetMultibootParent((*(void * *)data_027e018c)), 1);
            if ((u32)(st - 3) <= 2) {
                MultibootParent_StartDownloadAll((MultibootParent *)NetManager_GetMultibootParent((*(void * *)data_027e018c)));
            }
        }
    }
}

void ScriptNet_HasSingleCardGuest(void *unused, UnkReq_02051664 *o)
{
    void *r = 0;
    if (NetManager_GetMultibootParent((*(void * *)data_027e018c)) != 0)
        r = MultibootParent_GetChildInfo((MultibootParent *)NetManager_GetMultibootParent((*(void * *)data_027e018c)), 1);
    ScriptVariant_SetInt(o->f14, r != 0);
}

void ScriptNet_StoreSingleCardGuestName(void) {
    s32 t0 = NetManager_GetMultibootParent((u8 *)(*(u32 *)data_027e018c));
    if (t0 != 0) {
        s32 t1 = NetManager_GetMultibootParent((u8 *)(*(u32 *)data_027e018c));
        s32 t2 = (s32)MultibootParent_GetChildInfo((MultibootParent *)t1, 1);
        if (t2 != 0) {
            RaceResults_SetOpponentName((RaceResults *)*(u32 *)((u8 *)&gRaceResults), (UnkBlob_020208a0 *)(t2 + 0x2));
        }
    }
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
static inline void CopyName(UnkBuf_020516d0 *d, MultibootChildInfo *e) {
    u8 *dd = (u8 *)d;
    u8 *ss = (u8 *)&(*(UnkName_020516d0 *)&e->user.name);
    u32 k = 0x14;
    do {
        *dd++ = *ss++;
    } while (--k);
    d->term = 0;
}

static inline void Get(u32 *d, u32 x) { *d = x; }
static inline void VarInit(ScriptVariant *v, s32 a, u8 b) {
    v->value = a;
    v->type = b;
    ((void (*)(s32, u8))ScriptValue_AddRef)(a, b);
}

void ScriptNet_GetSingleCardPlayerName(void *unused, UnkArg_020516d0 *arg) {
    UnkBuf_020516d0 name;
    ScriptVariant v;
    UnkDst_020516d0 *dst;
    const char *s;

    VarInit(&v, arg->pkt->f0, *arg->type);
    Get((u32 *)&dst, v.value);
    if (arg->pkt->f4 == 0) {
        s = (const char *)((*(u8 * *)&gGameData) + 0x10 + (*(u8 * *)&gGameData)[0x1484] * 0x18);
    } else {
        u16 *n = NULL;
        if (NetManager_GetMultibootParent((*(void * *)data_027e018c)) != 0) {
            MultibootChildInfo *p = MultibootParent_GetChildInfo((MultibootParent *)NetManager_GetMultibootParent((*(void * *)data_027e018c)), (u16)arg->pkt->f4);
            if (p != NULL) {
                CopyName(&name, p);
                n = (u16 *)&name;
            }
        } else {
            n = (u16 *)RaceResults_GetOpponentName((s32)gRaceResults);
        }
        s = ((const char * (*)(u16 *, u32))Text_ToPrintableAscii)(n, Hash_Lookup2(data_0210883c, strlen(data_0210883c), 0x04c11db7));
    }
    if (s != NULL) {
        OS_SPrintf(dst->f8, data_021086a8, s);
    } else {
        dst->f8[0] = 0;
    }
    ScriptVariant_dtor((s32)&v);
}

void ScriptNet_KickSingleCardGuest(void) {
    s32 t0 = NetManager_GetMultibootParent((u8 *)(*(u32 *)data_027e018c));
    if (t0 != 0) {
        s32 t1 = NetManager_GetMultibootParent((u8 *)(*(u32 *)data_027e018c));
        MultibootParent_KickChild((MultibootParent *)t1, 1);
    }
}

void ScriptNet_StartSingleCardRace(s32 p0, u8 *p1) {
    SingleCardRace_Start(*(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0xc));
}

void ScriptNet_UpdateSingleCardStart(void *unused, UnkArg_020517d8 *arg)
{
    ScriptVariant_SetInt(arg->f14, 0);
    if (NetManager_GetWfsShare((*(void * *)data_027e018c)) == 0 && NetManager_GetLinkType((*(void * *)data_027e018c)) == 0 &&
        NetManager_CreateWfsShare((*(void * *)data_027e018c)) != 0) {
        UnkCfg_020517d8 *c;
        NetManager_StartHostLink((*(void * *)data_027e018c), 0, 2);
        ((u8 * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c))[0x31d7] = 0;
        ((UnkCfg_020517d8 * (*)(void *))WirelessHostLink_GetGameInfo)(((u8 * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c)))->f58 = 1;
        WfsShare_Begin((u8 *)NetManager_GetWfsShare((*(void * *)data_027e018c)), 1);
        c = ((UnkCfg_020517d8 * (*)(void *))WirelessHostLink_GetGameInfo)(((u8 * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c)));
        c->a = (u8)arg->pkt->f0;
        c->b = (u8)arg->pkt->f4;
        c->c = (u8)arg->pkt->f8;
        c->d = (u8)arg->pkt->fc;
    }
    if (NetManager_GetWfsShare((*(void * *)data_027e018c)) != 0 && ((s32 (*)(void *))WfsShare_GetCurrentBitmap)((void *)NetManager_GetWfsShare((*(void * *)data_027e018c))) == 3 &&
        ((BOOL (*)(void *))WfsShare_HasReceivedPacket)((void *)NetManager_GetWfsShare((*(void * *)data_027e018c)))) {
        WirelessHostLink_RequestSetMpFrequency((s32)((u8 * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c)), 0);
        WirelessHostLink_RequestCloseEntry((s32)((u8 * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c)));
        ScriptVariant_SetInt(arg->f14, 1);
    }
}

void ScriptNet_CancelSingleCardStart(void) {
    NetManager_Stop((u8 *)(*(u32 *)data_027e018c));
    NetManager_IsStopped((UnkMgr_w11 *)(*(u32 *)data_027e018c), 1);
}

void ScriptNet_UpdateFriendServer(void) {
    s32 t0 = *(u32 *)data_027e018c;
    if (t0 != 0) {
        s32 t1 = NetManager_GetWfcLink((u8 *)t0);
        if (t1 != 0) {
            NetManager_GetWfcLink((u8 *)(*(u32 *)data_027e018c));
            ((s32 (*)())WfcLink_RequestUpdateServers)();
        }
    }
}

void ScriptNet_NextLeaderboardPage(void)
{
    u32 n;
    UnkObj_02051944 *obj = (*(UnkG_02051944 *)gLeaderboardTimes).f4;
    if (obj != 0) {
        u32 v;
        n = obj->f1335 / 6u;
        if (n % 6u == 0)
            n--;
        v = obj->f1344 + 1;
        if (v > n) {
            obj->f1344 = 0;
            return;
        }
        obj->f1344 = v;
    }
}

void ScriptNet_PrevLeaderboardPage(void) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x1344);
        if (t1 != 0) {
            *(u32 *)((u8 *)t0 + 0x1344) = (t1 - 0x1);
        }
    }
}

void ScriptNet_GetLeaderboardPageCount(void *unused, UnkReq_020519a8 *o)
{
    UnkObj_020519a8 *obj = (*(UnkG_020519a8 *)gLeaderboardTimes).f4;
    if (obj != 0) {
        u8 n = obj->f1335;
        u32 pages = n / 6u;
        if (n % 6u != 0)
            pages++;
        ScriptVariant_SetUlong(o->f14, pages);
    }
}

void ScriptNet_GetLeaderboardOwnRow(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 != 0) {
        s32 t1 = Leaderboards_GetOwnRow((Leaderboards *)t0);
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), t1);
    }
}

void ScriptNet_unk_02051a04(void) {
}

#pragma thumb reset

static inline BOOL Has_02051a08(u8 i)
{
    u8 *q;
    if (i >= 0x18)
        return FALSE;
    q = (*(u8 * *)&gGameData) + 0x126;
    if (q == 0)
        return FALSE;
    if (SaveData_GetBit((*(u8 * *)&gGameData) + 0x174, i, q + 0x48))
        return TRUE;
    return FALSE;
}

#pragma thumb on
void ScriptNet_GetPendingUploadTrack(void *unused, UnkReq_02051a08 *o)
{
    s32 want = o->fc[0];
    s32 n = 0;
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (Has_02051a08(i)) {
            if (n == want) {
                ScriptVariant_SetInt(o->f14, i);
                return;
            }
            n++;
        }
    }
    ScriptVariant_SetInt(o->f14, -1);
}
#pragma thumb reset

