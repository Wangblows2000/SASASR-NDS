#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 a;
    s32 type;
} UnkVar_0204f888;

typedef struct {
    u8 pad[8];
    s32 f8;
    u32 fc;
    u32 f10;
} UnkMsg_0204f888;

typedef struct {
    u8 pad[0x14];
    u32 f14;
} UnkPlayer_0204f888;

typedef struct {
    u8 pad[0x1330];
    u32 f1330;
    u8 pad1334[0x14];
    u32 f1348;
} UnkObj_0204f888;

typedef struct {
    void *f0;
    UnkObj_0204f888 *f4;
} UnkG_0204f888;

extern UnkG_0204f888 gLeaderboardTimes;
extern void *gRaceResults;
extern void *gFrontEnd;
extern void *data_027e018c;
extern u8 gScriptArrayType[];
extern char data_021084e4[];
extern char data_021086ac[];
extern char data_021086d0[];
extern char data_021086e8[];
extern char data_02108700[];
extern char data_02108718[];
extern char data_02108734[];
extern char data_02108754[];
extern char data_02108774[];
extern char data_02108794[];
extern char data_021087b0[];
extern char data_021087d0[];
u32 strlen(const char *s);
u32 Hash_Lookup2(const char *s, u32 len, u32 poly);
void FrontEnd_PostEvent(void *mgr, u32 hash, UnkVar_0204f888 *v);
void ScriptVariant_dtor(UnkVar_0204f888 *v);
void ScriptVariant_ctorCopy(UnkVar_0204f888 *dst, UnkVar_0204f888 *src);
void ScriptArrayType_CreateArray(void *self, UnkVar_0204f888 *v, s32 n);
void ScriptArrayType_SetAt(void *self, UnkVar_0204f888 *v, s32 i, UnkVar_0204f888 *e);
BOOL RaceResults_AddWinPlayer(void *p, u32 id);
BOOL RaceResults_RemoveWinPlayer(void *p, u32 id);
BOOL RaceResults_SetWins(void *p, u32 id, u32 val);
void RaceResults_ClearWinPlayers(void *p);
UnkPlayer_0204f888 *FrontEnd_GetPlayerData(void *, u32, s32);
void NetStatus_SetError(u32 id, u32 mode);
void *NetManager_GetSession(void *);
u32 NetSession_GetLocalPlayer(void *);
BOOL NetSession_IsPlayerActive(void *, u32);
void FriendKeyExchange_OnFriendData(void *, UnkMsg_0204f888 *);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

void ScriptNet_OnEvent(void *unused, UnkMsg_0204f888 *msg) {
    UnkVar_0204f888 arr;
    u32 x;
    u32 y;
    UnkVar_0204f888 v1;
    UnkVar_0204f888 v6;
    UnkVar_0204f888 v7;
    UnkVar_0204f888 v11a;
    UnkVar_0204f888 v11b;
    UnkVar_0204f888 v10;
    UnkVar_0204f888 v4;
    UnkVar_0204f888 v13;
    UnkVar_0204f888 t0;
    UnkVar_0204f888 t1;
    UnkVar_0204f888 t2;
    UnkVar_0204f888 v0;
    UnkVar_0204f888 v5;
    UnkObj_0204f888 *o;
    u8 c;
    u32 i;
    BOOL found;

    o = gLeaderboardTimes.f4;
    if (o != 0) {
        switch (msg->f8) {
        case 2:
            o->f1330 = 0;
            break;
        case 3:
            break;
        case 5:
            break;
        case 13:
            o->f1348 = Hash_Lookup2(data_021084e4, strlen(data_021084e4), 0x04c11db7);
            break;
        }
    }
    switch (msg->f8) {
    case 1:
        v1.a = 0;
        v1.type = 2;
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_021086ac, strlen(data_021086ac), 0x04c11db7), &v1);
        ScriptVariant_dtor(&v1);
        return;
    case 6:
        c = *(u8 *)&msg->fc;
        RaceResults_AddWinPlayer(gRaceResults, c);
        RaceResults_SetWins(gRaceResults, c, FrontEnd_GetPlayerData(gFrontEnd, c, 1)->f14);
        v6.a = 0;
        v6.type = 2;
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_021086d0, strlen(data_021086d0), 0x04c11db7), &v6);
        ScriptVariant_dtor(&v6);
        return;
    case 7:
        c = *(u8 *)&msg->fc;
        RaceResults_AddWinPlayer(gRaceResults, c);
        RaceResults_SetWins(gRaceResults, c, FrontEnd_GetPlayerData(gFrontEnd, c, 1)->f14);
        v7.a = 0;
        v7.type = 2;
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_021086e8, strlen(data_021086e8), 0x04c11db7), &v7);
        ScriptVariant_dtor(&v7);
        return;
    case 11:
        RaceResults_RemoveWinPlayer(gRaceResults, *(u8 *)&msg->fc);
        found = FALSE;
        v11a.a = 0;
        v11a.type = 2;
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_02108700, strlen(data_02108700), 0x04c11db7), &v11a);
        ScriptVariant_dtor(&v11a);
        for (i = 0; i < 4; i++) {
            if (i != NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c)) && NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i)) {
                found = TRUE;
            }
        }
        if (found) {
            return;
        }
        v11b.a = 0;
        v11b.type = 2;
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_02108718, strlen(data_02108718), 0x04c11db7), &v11b);
        ScriptVariant_dtor(&v11b);
        return;
    case 10:
        RaceResults_ClearWinPlayers(gRaceResults);
        v10.a = 0;
        v10.type = 2;
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_02108734, strlen(data_02108734), 0x04c11db7), &v10);
        ScriptVariant_dtor(&v10);
        return;
    case 4:
        v4.a = 0;
        v4.type = 2;
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_02108754, strlen(data_02108754), 0x04c11db7), &v4);
        ScriptVariant_dtor(&v4);
        return;
    case 13:
        NetStatus_SetError(msg->fc, msg->f10);
        v13.a = 0;
        v13.type = 2;
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_02108774, strlen(data_02108774), 0x04c11db7), &v13);
        ScriptVariant_dtor(&v13);
        RaceResults_ClearWinPlayers(gRaceResults);
        return;
    case 15:
        arr.a = 0;
        arr.type = 0;
        x = 0;
        y = 0;
        MI_CpuCopy8(&msg->fc, &x, 4);
        MI_CpuCopy8(&msg->f10, &y, 4);
        ScriptArrayType_CreateArray(gScriptArrayType, &arr, 2);
        t0.a = x;
        t0.type = 2;
        ScriptArrayType_SetAt(gScriptArrayType, &arr, 0, &t0);
        ScriptVariant_dtor(&t0);
        t1.a = y;
        t1.type = 2;
        ScriptArrayType_SetAt(gScriptArrayType, &arr, 1, &t1);
        ScriptVariant_dtor(&t1);
        ScriptVariant_ctorCopy(&t2, &arr);
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_02108794, strlen(data_02108794), 0x04c11db7), &t2);
        ScriptVariant_dtor(&t2);
        RaceResults_ClearWinPlayers(gRaceResults);
        ScriptVariant_dtor(&arr);
        return;
    case 0:
        v0.a = 0;
        v0.type = 2;
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_021087b0, strlen(data_021087b0), 0x04c11db7), &v0);
        ScriptVariant_dtor(&v0);
        return;
    case 5:
        v5.a = 0;
        v5.type = 2;
        FrontEnd_PostEvent(gFrontEnd, Hash_Lookup2(data_021087d0, strlen(data_021087d0), 0x04c11db7), &v5);
        ScriptVariant_dtor(&v5);
        return;
    case 8:
        FriendKeyExchange_OnFriendData((u8 *)NetManager_GetSession(data_027e018c) + 0x440, msg);
        return;
    }
}

#pragma thumb reset
