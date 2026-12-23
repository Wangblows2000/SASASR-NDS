// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Menu/ScriptNetwork.h"
#include "engine/Core/Lookup2Hash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Input/Pad.h"
#include "engine/Script/ScriptVm.h"
#include "engine/Text/StringConvert.h"
#include "engine/Text/UiFont.h"
#include "game/Items/Pickup.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/FrontEnd.h"
#include "game/Menu/NetErrorMenu.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/FriendKeyExchange.h"
#include "game/Network/NetLink.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/NetStatus.h"
#include "game/Network/RequestLimiter.h"
#include "game/Network/WfcLink.h"
#include "game/Network/WirelessClientLink.h"
#include "game/Network/WirelessHostLink.h"
#include "game/Race/GameMode.h"
#include "game/Results/RaceResults.h"
#include "game/Save/GameData.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/DWC/main/dwc_main.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/ranking/dwc_ranking.h"
#include "libs/MSL/common/msl_qsort.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/math/checksum.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/os/os_system.h"

typedef struct H_0204fea8 H_0204fea8;
typedef struct H_02050818 H_02050818;
typedef struct H_020508bc H_020508bc;
typedef struct H_02050a4c H_02050a4c;
typedef struct UnkArgs_0204f514 UnkArgs_0204f514;
typedef struct UnkArr_0204fea8 UnkArr_0204fea8;
typedef struct UnkEnt40_w13 UnkEnt40_w13;
typedef struct UnkEnt_0204ea74 UnkEnt_0204ea74;
typedef struct UnkEnt_0204f068 UnkEnt_0204f068;
typedef struct UnkEnt_02050aac UnkEnt_02050aac;
typedef struct UnkG_0204df6c UnkG_0204df6c;
typedef struct UnkG_0204e488 UnkG_0204e488;
typedef struct UnkG_0204e688 UnkG_0204e688;
typedef struct UnkG_0204ec54 UnkG_0204ec54;
typedef struct UnkG_0204f168 UnkG_0204f168;
typedef struct UnkG_0204f888 UnkG_0204f888;
typedef struct UnkMgr_w11 UnkMgr_w11;
typedef struct UnkMsg3_0204f634 UnkMsg3_0204f634;
typedef struct UnkMsg8_0204f634 UnkMsg8_0204f634;
typedef struct UnkObj_0204f888 UnkObj_0204f888;
typedef struct UnkOpts_0204e62c UnkOpts_0204e62c;
typedef struct UnkParams_0204e688 UnkParams_0204e688;
typedef struct UnkPlayer_0204f888 UnkPlayer_0204f888;
typedef struct UnkPlayer_02050818 UnkPlayer_02050818;
typedef struct UnkPlayer_020508bc UnkPlayer_020508bc;
typedef struct UnkRec_0204fea8 UnkRec_0204fea8;
typedef struct UnkStruct_02043124 UnkStruct_02043124;
typedef struct UnkStruct_0204f714 UnkStruct_0204f714;
typedef struct UnkStruct_0204f808 UnkStruct_0204f808;

struct UnkG_0204e488 { u8 pad[0x174]; u8 f174[0xf8]; u8 f26c[4]; };

struct UnkEnt40_w13 {
    u32 f0;
    char f4[0xb];
    char ff[0xb];
    char f1a[0x16];
    u32 f30;
    u32 f34;
    u8 pad38[8];
};

struct UnkEnt_0204ea74 {
    u8 name[0x18];
};

struct UnkG_0204ec54 {
    u8 pad[0x26c];
    u8 f26c[4];
};

struct UnkOpts_0204e62c { u32 f0; u32 f4; u32 f8; u8 padc[0x104]; };

struct UnkG_0204e688 {
    u8 pad[0x26c];
    FriendRoster sub;
};

struct UnkParams_0204e688 {
    u32 type;
    u32 f4;
    u32 time;
    u32 fc;
    u32 ids[64];
};

struct UnkG_0204f168 { u8 pad[0x174]; u8 f174[4]; };

struct UnkEnt_0204f068 {
    s32 f0;
    u8 pad4[0xb];
    char f0f[0xb];
    char f1a[0x12];
    u32 f2c;
    u8 f30;
    u8 pad31[3];
    u32 f34;
    u32 f38;
    u32 f3c;
};

struct UnkG_0204df6c {
    u8 pad[0x174];
    u8 f174[0xf8];
    u8 f26c[4];
};

struct H_02050a4c { u32 v; };

struct UnkEnt_02050aac {
    u8 pad0[0x10];
    s32 f10;
};

struct H_0204fea8 { u32 v; };

struct UnkArr_0204fea8 {
    u8 pad0[8];
    void *f8;
};

struct UnkRec_0204fea8 {
    u16 name[0x2d];
    u16 f5a;
};

struct UnkStruct_0204f714 {
    u8 pad[0x31a8];
    u32 f31a8;
};

struct UnkStruct_0204f808 {
    u8 pad[0x31b6];
    u8 f31b6;
};

struct UnkPlayer_0204f888 {
    u8 pad[0x14];
    u32 f14;
};

struct UnkObj_0204f888 {
    u8 pad[0x1330];
    u32 f1330;
    u8 pad1334[0x14];
    u32 f1348;
};

struct UnkG_0204f888 {
    void *f0;
    UnkObj_0204f888 *f4;
};

struct UnkMsg3_0204f634 {
    u8 a;
    u8 b;
    u8 c;
};

struct UnkMsg8_0204f634 {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    u32 e;
};

struct UnkArgs_0204f514 {
    void *a;
    void *b;
    s32 c;
    void *d;
    s32 e;
};

struct H_02050818 { u32 v; };

struct UnkPlayer_02050818 {
    u8 pad0[9];
    u8 a : 2;
    u8 b : 1;
};

struct H_020508bc { u32 v; };

struct UnkPlayer_020508bc {
    u8 pad0[9];
    u8 a : 2;
    u8 b : 1;
};

#pragma thumb on

s32 LeaderboardTimes_SetBestLap(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 >= (u32)0x18) {
        return 0;
    }
    s32 t0 = (*(u32 *)((u8 *)&gGameData) + 0x126);
    if (t0 == 0) {
        return 0;
    }
    *(u16 *)((u8 *)t0 + ((s32)p1 << 1)) = p2;
    ((s32 (*)(...))GameData_SetLicenseDataDirty)(*(u32 *)((u8 *)&gGameData), p1, p2, ((u8 *)&gGameData));
    return 1;
}

s32 LeaderboardTimes_GetBestLap(s32 p0, s32 p1) {
    if ((u32)(s32)p1 >= (u32)0x18) {
        return 0;
    }
    s32 t0 = (*(u32 *)((u8 *)&gGameData) + 0x126);
    if (t0 == 0) {
        return 0;
    }
    return *(u16 *)((u8 *)t0 + ((s32)p1 << 1));
}

s32 LeaderboardTimes_SetCharacter(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 >= (u32)0x18) {
        return 0;
    }
    if ((s32)p2 >= 0x14) {
        return 0;
    }
    s32 t0 = (*(u32 *)((u8 *)&gGameData) + 0x126);
    if (t0 == 0) {
        return 0;
    }
    *(u8 *)((t0 + (s32)p1) + 0x30) = p2;
    ((s32 (*)(...))GameData_SetLicenseDataDirty)(*(u32 *)((u8 *)&gGameData), p1, p2, ((u8 *)&gGameData));
    return 1;
}

void LeaderboardTimes_SetUploadPending(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        s32 t0 = *(u32 *)((u8 *)&gGameData);
        s32 t1 = (*(u32 *)((u8 *)&gGameData) + 0x126);
        if (t1 != 0) {
            if ((s32)p2 != 0) {
                ((s32 (*)(...))SaveData_SetBit)((t0 + 0x174), p1, (t1 + 0x48), (t1 + 0x48));
            } else {
                ((s32 (*)(...))SaveData_ClearBit)((t0 + 0x174), p1, (t1 + 0x48), (t1 + 0x48));
            }
            GameData_SetLicenseDataDirty((u8 *)*(u32 *)((u8 *)&gGameData));
        }
    }
}

BOOL LeaderboardEntry_SetRankText(LeaderboardEntry *o, s32 v) {
    s32 len;
    s32 q;
    s32 pos;
    s32 cnt;
    s32 i;
    if (v > 10000000000LL) {
        return FALSE;
    }
    if (v < 0) {
        return FALSE;
    }
    {
    char buf[11] = {0};
    OS_SPrintf(buf, data_02108470, v);
    len = strlen(buf);
    q = (len - 1) / 3;
    if (q < 0) {
        q = 0;
    }
    pos = len + q;
    ((char *)&o->rankText)[pos--] = 0;
    cnt = 0;
    for (i = len - 1; i >= 0; i--) {
        ((char *)&o->rankText)[pos--] = buf[i];
        cnt++;
        if (cnt == 3) {
            ((char *)&o->rankText)[pos--] = ',';
            cnt = 0;
        }
    }
    }
    return TRUE;
}

s32 LeaderboardEntry_CompareLastUpdate(u8 *p0, u8 *p1) {
    return (*(u32 *)((u8 *)p1 + 0x34) - *(u32 *)((u8 *)p0 + 0x34));
}

static inline void InitElem(UnkStruct_0204dd98_e *e) {
    e->f0 = 0;
    e->f2c = 0;
    e->f30 = 1;
    e->f31 = 0;
    e->f34 = 0;
    e->f38 = 0;
    e->f3c = 0;
    __builtin__clear(e->a, sizeof(e->a));
    __builtin__clear(e->b, sizeof(e->b));
    __builtin__clear(e->c, sizeof(e->c));
}

UnkStruct_0204dd98 *Leaderboards_ctor(UnkStruct_0204dd98 *o) {
    UnkStruct_0204dd98_e *e;
    e = o->e0;
    do { InitElem(e); e++; } while (e < o->e0 + 6);
    e = o->e1;
    do { InitElem(e); e++; } while (e < o->e1 + 64);
    e = o->e2;
    do { InitElem(e); e++; } while (e < o->e2 + 6);
    o->f1300 = 0;
    o->f1304 = 0;
    o->f1308 = 0;
    o->f1309 = 0;
    o->f130c = 0;
    o->f1310 = 0;
    o->f1314 = 0xff;
    o->f1318 = 0;
    o->f131c = 0;
    o->f1320 = 0;
    o->f1324 = 0;
    o->f1328 = 0;
    o->f132c = 0;
    o->f1330 = 0;
    o->f1344 = 0;
    o->f1338 = 2;
    o->f133c = 3;
    o->f1340 = 1;
    __builtin__clear(o->f1334, sizeof(o->f1334));
    o->f1348 = Hash_Lookup2((const u8 *)data_02108484, strlen(data_02108484), 0x04c11db7);
    return o;
}

struct UnkSess_0204df6c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BOOL v3();
};

static inline BOOL Any_0204df6c(void) {
    u32 i;
    for (i = 0; i < 64; i++) {
        if (FriendRoster_IsFriendConfirmed((s32)(*(UnkG_0204df6c * *)&gGameData)->f26c, i)) {
            return TRUE;
        }
    }
    return FALSE;
}

u8 Leaderboards_Update(Leaderboards *o, u32 x) {
    u8 n;
    u32 i;
    o->errorKey = Hash_Lookup2((const u8 *)data_02108484, strlen(data_02108484), 0x04c11db7);
    if (o->isFinished) {
        o->loadedMask = 0;
    }
    if (o->loadedMask == 0) {
        if (!Any_0204df6c()) {
            o->loadedMask |= 2;
            o->emptyMask |= 2;
        }
        if (!SaveData_IsTimeTrialCompleted((*(UnkG_0204df6c * *)&gGameData)->f174, x)) {
            o->loadedMask |= 1;
            o->emptyMask |= 1;
        }
    }
    RequestLimiter_RemoveExpired((*(NetManager * *)data_027e018c)->requestLimiter);
    n = 10 - (*(NetManager * *)data_027e018c)->requestLimiter->count;
    if (n < ((u8 (*)(Leaderboards *, u32, u32))Leaderboards_CountNeededRequests)(o, x, 0)) {
        o->errorKey = Hash_Lookup2((const u8 *)data_0210849c, strlen(data_0210849c), 0x04c11db7);
        return 0;
    }
    if (!NetManager_GetLinkState((u8 *)(*(NetManager * *)data_027e018c)) || !((UnkSess_0204df6c * (*)(void *))NetManager_GetWfcLink)((*(NetManager * *)data_027e018c)) || ((UnkSess_0204df6c * (*)(void *))NetManager_GetWfcLink)((*(NetManager * *)data_027e018c))->v3()) {
        o->isFinished = 0;
        o->errorKey = Hash_Lookup2((const u8 *)data_021084c0, strlen(data_021084c0), 0x04c11db7);
        return 1;
    }
    if (o->state == 6) {
        o->isFinished = 0;
        o->errorKey = Hash_Lookup2((const u8 *)data_021084c0, strlen(data_021084c0), 0x04c11db7);
        return 1;
    }
    if (!WfcLink_IsRankingReady((s32)((UnkSess_0204df6c * (*)(void *))NetManager_GetWfcLink)((*(NetManager * *)data_027e018c)))) {
        o->type = 0;
        o->loadedMask = 0;
        o->emptyMask = 0;
        o->isFinished = 0;
        o->regionMask = 0xff;
        o->track = x;
        WfcLink_RequestRankingInit((s32)((UnkSess_0204df6c * (*)(void *))NetManager_GetWfcLink)((*(NetManager * *)data_027e018c)));
        o->state = 1;
    }
    if (o->state == 1) {
        Leaderboards_Process((UnkStruct_0204e510 *)o);
        return o->isFinished;
    }
    for (i = 0; i < 3; i++) {
        if (!((1 << i) & o->loadedMask)) {
            if (o->state == 0) {
                RequestLimiter_RemoveExpired((*(NetManager * *)data_027e018c)->requestLimiter);
                if (!RequestLimiter_TryAdd((*(NetManager * *)data_027e018c)->requestLimiter)) {
                    Leaderboards_Process((UnkStruct_0204e510 *)o);
                    return o->isFinished;
                }
                Leaderboards_RequestTable((UnkStruct_0204f168 *)o, i, 1);
            }
            Leaderboards_Process((UnkStruct_0204e510 *)o);
            return o->isFinished;
        }
    }
    o->type = 3;
    o->type = Leaderboards_GetNextType((UnkStruct_0204e3c0 *)o);
    o->isFinished = 1;
    return o->isFinished;
}

#pragma thumb reset

/* w13: object with three 0x40-byte entry tables selected by mode at +0x1300. */

#pragma thumb on
u8 Leaderboards_GetEntryCharacter(Leaderboards *o, u32 idx) {
    u8 k;
    if (idx >= 6) {
        return 0;
    }
    if (o->type >= 3 || o->type < 0) {
        return 0;
    }
    if (o->type == 0) {
        return ((UnkEnt40_w13 *)&o->nearRows)[idx].f0;
    }
    if (o->type == 1) {
        k = idx + o->page * 6;
        if (*(u8 *)&((UnkEnt40_w13 *)&o->friendRows)[0].f30 == 0) {
            k++;
        }
        return ((UnkEnt40_w13 *)&o->friendRows)[k].f0;
    }
    if (o->type == 2) {
        return ((UnkEnt40_w13 *)&o->topRows)[idx].f0;
    }
    return 0;
}
#pragma thumb reset

/* w13: object with three 0x40-byte entry tables selected by mode at +0x1300. */

#pragma thumb on
char * Leaderboards_GetEntryRankText(Leaderboards *o, u32 idx) {
    u8 k;
    UnkEnt40_w13 *e;
    if (idx >= 6) {
        return 0;
    }
    if (o->type >= 3 || o->type < 0) {
        return 0;
    }
    if (o->type == 0) {
        e = &((UnkEnt40_w13 *)&o->nearRows)[idx];
        return e->f4;
    }
    if (o->type == 1) {
        k = idx + o->page * 6;
        if (*(u8 *)&((UnkEnt40_w13 *)&o->friendRows)[0].f30 == 0) {
            k++;
        }
        e = &((UnkEnt40_w13 *)&o->friendRows)[k];
        return e->f4;
    }
    if (o->type == 2) {
        e = &((UnkEnt40_w13 *)&o->topRows)[idx];
        return e->f4;
    }
    return 0;
}
#pragma thumb reset

/* w13: object with three 0x40-byte entry tables selected by mode at +0x1300. */

#pragma thumb on
char * Leaderboards_GetEntryName(Leaderboards *o, u32 idx) {
    u8 k;
    UnkEnt40_w13 *e;
    if (idx >= 6) {
        return 0;
    }
    if (o->type >= 3 || o->type < 0) {
        return 0;
    }
    if (o->type == 0) {
        e = &((UnkEnt40_w13 *)&o->nearRows)[idx];
        return e->ff;
    }
    if (o->type == 1) {
        k = idx + o->page * 6;
        if (*(u8 *)&((UnkEnt40_w13 *)&o->friendRows)[0].f30 == 0) {
            k++;
        }
        e = &((UnkEnt40_w13 *)&o->friendRows)[k];
        return e->ff;
    }
    if (o->type == 2) {
        e = &((UnkEnt40_w13 *)&o->topRows)[idx];
        return e->ff;
    }
    return 0;
}
#pragma thumb reset

/* w13: object with three 0x40-byte entry tables selected by mode at +0x1300. */

#pragma thumb on
char * Leaderboards_GetEntryTimeText(Leaderboards *o, u32 idx) {
    u8 k;
    UnkEnt40_w13 *e;
    if (idx >= 6) {
        return 0;
    }
    if (o->type >= 3 || o->type < 0) {
        return 0;
    }
    if (o->type == 0) {
        e = &((UnkEnt40_w13 *)&o->nearRows)[idx];
        return e->f1a;
    }
    if (o->type == 1) {
        k = idx + o->page * 6;
        if (*(u8 *)&((UnkEnt40_w13 *)&o->friendRows)[0].f30 == 0) {
            k++;
        }
        e = &((UnkEnt40_w13 *)&o->friendRows)[k];
        return e->f1a;
    }
    if (o->type == 2) {
        e = &((UnkEnt40_w13 *)&o->topRows)[idx];
        return e->f1a;
    }
    return 0;
}
#pragma thumb reset

/* w13: object with three 0x40-byte entry tables selected by mode at +0x1300. */

#pragma thumb on
u32 Leaderboards_GetEntryLastUpdate(Leaderboards *o, u32 idx) {
    u8 k;
    if (idx >= 6) {
        return 0;
    }
    if (o->type >= 3 || o->type < 0) {
        return 0;
    }
    if (o->type == 0) {
        return ((UnkEnt40_w13 *)&o->nearRows)[idx].f34;
    }
    if (o->type == 1) {
        k = idx + o->page * 6;
        if (*(u8 *)&((UnkEnt40_w13 *)&o->friendRows)[0].f30 == 0) {
            k++;
        }
        return ((UnkEnt40_w13 *)&o->friendRows)[k].f34;
    }
    if (o->type == 2) {
        return ((UnkEnt40_w13 *)&o->topRows)[idx].f34;
    }
    return 0;
}
#pragma thumb reset

static inline s32 w56_getid(void) {
    u8 buf[12];
    u8 *g = (*(u8 * *)&gGameData);
    s32 r;
    DWC_CreateExchangeToken((FriendRoster *)(g + 0x26c), (DWCFriendData *)buf);
    r = DWC_GetGsProfileId((FriendRoster *)(g + 0x26c), buf);
    if (r == 0) {
        r = 0;
    } else if (r == -1) {
        r = 0;
    }
    return r;
}

static inline BOOL w56_match(UnkStruct_0204e3c0 *o) {
    if (o->mode == 1) {
        u32 i;
        for (i = 0; i < 64; i++) {
            if ((u8)o->slots[i].rankText[0] != 0) {
                if (o->slots[i].character == w56_getid()) {
                    return TRUE;
                }
                return FALSE;
            }
        }
    }
    return FALSE;
}

#pragma thumb on
s32 Leaderboards_GetNextType(UnkStruct_0204e3c0 *o) {
    s32 st;
    BOOL ok = DWC_CheckHasProfile((*(u8 * *)&gGameData) + 0x26c) != 0;
    if (ok) {
        st = o->f1300 + 1;
        if (st >= 3) {
            st = 0;
        }
        if (st == 0 && (o->flags & 1)) {
            st = 1;
        }
        if (st == 1) {
            if ((o->flags & 2) || o->mode == 0 || w56_match(o)) {
                st = 2;
            }
        }
    } else {
        st = 2;
    }
    return st;
}

static inline BOOL Any_0204e488(void) {
    u32 i;
    for (i = 0; i < 64; i++) {
        if (FriendRoster_IsFriendConfirmed((s32)(*(UnkG_0204e488 * *)&gGameData)->f26c, i)) {
            return TRUE;
        }
    }
    return FALSE;
}
u8 Leaderboards_CountNeededRequests(Leaderboards *o, u32 x) {
    u8 cnt = 0;
    if (!(o->loadedMask & 1)) {
        cnt++;
    }
    if (!(o->loadedMask & 2)) {
        if (Any_0204e488()) {
            cnt++;
        }
    }
    if (!(o->loadedMask & 4)) {
        cnt++;
        if (SaveData_IsTimeTrialCompleted((*(UnkG_0204e488 * *)&gGameData)->f174, x)) {
            cnt++;
        }
    }
    return cnt;
}

void Leaderboards_Process(UnkStruct_0204e510 *o) {
    if (o->f1324 != 0) {
        switch (((s32 (*)(UnkStruct_0204e510 *))DWC_RnkProcess)(o)) {
        case 0:
            break;
        case 1:
        case 0xf:
            o->f1324 = 0;
            break;
        case 0xe:
            if (o->f1330 == 3 && o->f1308 < 0x18) {
                u8 *g = (u8 *)gGameData;
                u8 *p = g + 0x126;
                if (p != 0) {
                    SaveData_ClearBit((s32)(g + 0x174), o->f1308, (s32)(p + 0x48));
                    GameData_SetLicenseDataDirty((u8 *)gGameData);
                }
            }
            o->f1324 = 0;
            break;
        }
    } else {
        switch (o->f1330) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            Leaderboards_PutScore((Leaderboards *)o, o->f1308, o->f1314);
            break;
        case 4:
            DWC_RnkResGetOrder((u32 *)o->f1318);
            if (RequestLimiter_TryAdd((*(NetManager * *)data_027e018c)->requestLimiter)) {
                Leaderboards_RequestScores((Leaderboards *)o, o->f1308, o->f1314, o->arr[o->f1300], 6);
            }
            break;
        case 5:
            o->f132c = Leaderboards_ReadResults((UnkObj_0204ec54 *)o);
            o->f1330 = 0;
            { u32 *pm = &o->f1304; s32 *pi = &o->f1300; *pm |= 1 << *pi; (*pi)++; }
            break;
        }
    }
}

void Leaderboards_RequestOrder(Leaderboards *o, u32 a, u32 b) {
    UnkOpts_0204e62c opts;
    s32 r;
    if (o->isRequestActive == 0) {
        opts.f0 = 8;
        opts.f8 = 0;
        opts.f4 = 0;
        r = DWC_RnkGetScoreAsync((s32)NULL, a, (void *)b, (UnkCfg_0208f0d4 *)&opts);
        o->state = 4;
        switch (r) {
        case 0:
            o->isRequestActive = 1;
            break;
        case 1:
            break;
        case 2:
            break;
        case 10:
            break;
        case 11:
            break;
        case 12:
            break;
        }
    }
}

static inline DWCFriendData *Ent_0204e688(FriendRoster *s, u32 i) {
    return (DWCFriendData *)((u32)s + 0x40) + i;
}

void Leaderboards_RequestScores(Leaderboards *o, u32 a, u32 b, u32 c, u32 time) {
    UnkParams_0204e688 p;
    UnkG_0204e688 *g;
    s32 n;
    u32 i;
    s32 r;
    u32 idx;

    if (o->isRequestActive != 0) {
        return;
    }
    switch (c) {
    case 0:
        return;
    case 1:
        if (time > 30) {
            time = 30;
        }
        p.type = 12;
        p.f4 = 0;
        p.time = time;
        p.fc = 0;
        break;
    case 2:
    case 4:
    case 5:
        if (time > 30) {
            time = 30;
        }
        p.type = 12;
        p.f4 = 0;
        p.time = time;
        p.fc = 0;
        break;
    case 3:
        if (time > 30) {
            time = 30;
        }
        p.type = 0x10c;
        p.time = time;
        g = (UnkG_0204e688 *)gGameData;
        n = 0;
        p.f4 = 0;
        p.fc = 0;
        for (i = 0; i < 64; i++) {
            if (FriendRoster_IsFriendConfirmed((s32)&g->sub, i) && ((BOOL (*)(DWCFriendData *))DWC_IsValidFriendData)(Ent_0204e688(&g->sub, i)) && ((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(Ent_0204e688(&g->sub, i)) == 3) {
                p.ids[n] = DWC_GetGsProfileId(&g->sub, Ent_0204e688(&g->sub, i));
                n++;
            }
        }
        if (n == 0) {
            o->emptyMask |= 2;
            o->state = 0;
            { u32 *pm = &o->loadedMask; u32 *pi = (u32 *)&o->type; *pm |= 1 << *pi; (*pi)++; }
            o->counts[1] = 0;
            return;
        }
        for (; n < 64; n++) {
            p.ids[n] = 0;
        }
        break;
    }
    r = DWC_RnkGetScoreAsync(c, a, (void *)b, (UnkCfg_0208f0d4 *)&p);
    o->state = 5;
    o->emptyMask &= ~(1 << o->type);
    switch (r) {
    case 1:
        o->emptyMask |= 1 << o->type;
        o->state = 6;
        o->errorKey = Hash_Lookup2((const u8 *)data_021084e4, strlen(data_021084e4), 0x04c11db7);
        return;
    case 10:
        o->emptyMask |= 1 << o->type;
        o->state = 6;
        o->errorKey = Hash_Lookup2((const u8 *)data_02108504, strlen(data_02108504), 0x04c11db7);
        return;
    case 2:
        o->emptyMask |= 1 << o->type;
        o->state = 6;
        o->errorKey = Hash_Lookup2((const u8 *)data_0210852c, strlen(data_0210852c), 0x04c11db7);
        return;
    case 11:
        o->emptyMask |= 1 << o->type;
        o->state = 6;
        o->errorKey = Hash_Lookup2((const u8 *)data_02108558, strlen(data_02108558), 0x04c11db7);
        return;
    case 12:
        o->emptyMask |= 1 << o->type;
        o->state = 6;
        o->errorKey = Hash_Lookup2((const u8 *)data_02108584, strlen(data_02108584), 0x04c11db7);
        return;
    case 0:
    default:
        o->isRequestActive = 1;
        break;
    }
}

struct UnkSess_0204e8e8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BOOL v3();
};

static inline BOOL Has_0204e8e8(u8 i) {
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

BOOL Leaderboards_UploadPendingTimes(Leaderboards *o) {
    u8 n;
    u8 i;
    o->errorKey = Hash_Lookup2((const u8 *)data_02108484, strlen(data_02108484), 0x04c11db7);
    n = 0;
    for (i = 0; i < 0x18; i++) {
        if (Has_0204e8e8(i)) {
            n++;
        }
    }
    if (n == 0) {
        return TRUE;
    }
    if (!NetManager_GetLinkState((u8 *)(*(void * *)data_027e018c)) || !((UnkSess_0204e8e8 * (*)(void *))NetManager_GetWfcLink)((*(void * *)data_027e018c)) || ((UnkSess_0204e8e8 * (*)(void *))NetManager_GetWfcLink)((*(void * *)data_027e018c))->v3()) {
        o->isFinished = 0;
        o->errorKey = Hash_Lookup2((const u8 *)data_021084c0, strlen(data_021084c0), 0x04c11db7);
        return TRUE;
    }
    if (o->state == 6) {
        o->isFinished = 0;
        return TRUE;
    }
    if (!WfcLink_IsRankingReady((s32)((UnkSess_0204e8e8 * (*)(void *))NetManager_GetWfcLink)((*(void * *)data_027e018c))) && o->state != 1) {
        o->emptyMask = 0;
        o->isFinished = 0;
        o->regionMask = 4;
        o->track = 0;
        WfcLink_RequestRankingInit((s32)((UnkSess_0204e8e8 * (*)(void *))NetManager_GetWfcLink)((*(void * *)data_027e018c)));
        o->state = 1;
    }
    if (o->state == 1) {
        Leaderboards_Process((UnkStruct_0204e510 *)o);
        return FALSE;
    }
    for (; o->track < 0x18; o->track++) {
        if (Has_0204e8e8(o->track)) {
            o->state = 3;
            Leaderboards_Process((UnkStruct_0204e510 *)o);
            return FALSE;
        }
    }
    return TRUE;
}

static inline u16 GetId_0204ea74(u32 idx) {
    u16 id = 0;
    u8 *q;
    if ((*(void * *)gLeaderboardTimes) != 0 && idx < 0x18) {
        q = (*(u8 * *)&gGameData) + 0x126;
        if (q != 0) {
            id = ((u16 *)q)[idx];
        }
    }
    return id;
}

static inline u32 Inner_0204ea74(u32 idx) {
    u8 *q;
    u8 v = 0;
    if (idx < 0x18) {
        q = (*(u8 * *)&gGameData) + 0x126;
        if (q != 0) {
            v = q[idx + 0x30];
        }
    }
    return v;
}

void Leaderboards_PutScore(Leaderboards *o, u32 idx, u32 b) {
    u16 id;
    u8 i;
    UnkEnt_0204ea74 *e;
    LeaderboardRecord m;

    RequestLimiter_RemoveExpired((*(NetManager * *)data_027e018c)->requestLimiter);
    if (!RequestLimiter_TryAdd((*(NetManager * *)data_027e018c)->requestLimiter)) {
        o->errorKey = Hash_Lookup2((const u8 *)data_0210849c, strlen(data_0210849c), 0x04c11db7);
        return;
    }
    o->isRequestActive = 0;
    id = GetId_0204ea74(idx);
    if (id == 0) {
        return;
    }
    e = (UnkEnt_0204ea74 *)((*(u8 * *)&gGameData) + 0x10) + (*(u8 * *)&gGameData)[0x1484];
    {
        u16 buf[11] = {0};
        if (e != 0) {
        for (i = 0; i < 10; i++) {
            buf[i] = e->name[i];
        }
        buf[10] = 0;
        if ((*(void * *)gLeaderboardTimes) != 0) {
            m.character = Inner_0204ea74(idx);
        } else {
            m.character = 0;
        }
        MIi_CpuCopy16(buf, m.name, 0x18);
        m.name[11] = 0;
        m.checksum = MATH_CalcChecksum8((const u8 *)m.name, 0x1c);
        switch (DWC_RnkPutScoreAsync(idx, b, id, (u32)&m, 0x20)) {
        case 0:
            o->isRequestActive = 1;
            return;
        case 1:
            o->errorKey = Hash_Lookup2((const u8 *)data_021084e4, strlen(data_021084e4), 0x04c11db7);
            return;
        case 7:
            o->errorKey = Hash_Lookup2((const u8 *)data_021085ac, strlen(data_021085ac), 0x04c11db7);
            return;
        case 2:
            o->errorKey = Hash_Lookup2((const u8 *)data_0210852c, strlen(data_0210852c), 0x04c11db7);
            return;
        case 8:
            o->errorKey = Hash_Lookup2((const u8 *)data_021085d4, strlen(data_021085d4), 0x04c11db7);
            return;
        case 9:
            o->errorKey = Hash_Lookup2((const u8 *)data_02108600, strlen(data_02108600), 0x04c11db7);
            return;
        }
        }
    }
}

#pragma thumb reset

struct UnkId_0204ec54 {
    u32 v;
    UnkId_0204ec54() {}
    UnkId_0204ec54(const UnkId_0204ec54 &o) : v(o.v) {}
};

struct UnkEnt_0204ec54 {
    s32 f0;
    char f4[0xb];
    char f0f[0xb];
    char f1a[0x10];
    UnkId_0204ec54 f2c;
    u8 f30;
    u8 f31;
    u32 f34;
    u32 f38;
    u32 f3c;

    UnkEnt_0204ec54 &operator=(const UnkEnt_0204ec54 &s) {
        if (this != &s) {
            strcpy(f4, s.f4);
            strcpy(f1a, s.f1a);
            strcpy(f0f, s.f0f);
            f3c = s.f3c;
            f30 = s.f30;
            s32 v = s.f0;
            if (v < 0x14) {
                f0 = v;
            }
            f31 = s.f31;
            f38 = s.f38;
            f34 = s.f34;
        }
        return *this;
    }
};

#pragma thumb on
#pragma opt_dead_assignments off
static inline s32 GetId_0204ec54(void) {
    u8 tmp[0xc];
    UnkG_0204ec54 *g = (UnkG_0204ec54 *)gGameData;
    DWC_CreateExchangeToken((FriendRoster *)g->f26c, (DWCFriendData *)tmp);
    return DWC_GetGsProfileId((FriendRoster *)g->f26c, tmp);
}

u32 Leaderboards_ReadResults(UnkObj_0204ec54 *o) {
    DWCRnkData info;
    u32 count;
    int k;
    s32 r;
    u32 val;
    u32 prev;
    UnkEnt_0204ec54 *base;
    u32 run;
    u32 t;
    u32 i;
    u32 max;

    if (o->f1300 == 0) {
        base = (UnkEnt_0204ec54 *)o;
    } else if (o->f1300 == 1) {
        base = (UnkEnt_0204ec54 *)((u8 *)o + 0x180);
    } else if (o->f1300 == 2) {
        base = (UnkEnt_0204ec54 *)((u8 *)o + 0x1180);
    } else {
        base = 0;
    }
    o->f1330 = 0;
    switch (DWC_RnkResGetRowCount(&count)) {
    case 0:
        break;
    case 1:
        return 0;
    case 0x10:
        o->f1348 = Hash_Lookup2((const u8 *)data_02108628, strlen(data_02108628), 0x04c11db7);
        return 0;
    case 2:
        o->f1348 = Hash_Lookup2((const u8 *)data_0210852c, strlen(data_0210852c), 0x04c11db7);
        return 0;
    case 0x11:
        o->f1348 = Hash_Lookup2((const u8 *)data_02108650, strlen(data_02108650), 0x04c11db7);
        return 0;
    case 0x12:
        o->f1348 = Hash_Lookup2((const u8 *)data_02108678, strlen(data_02108678), 0x04c11db7);
        return 0;
    }
    switch (DWC_RnkResGetTotal((u32 *)o->f131c)) {
    case 0:
        break;
    case 1:
        return 0;
    case 0x10:
        return 0;
    case 2:
        return 0;
    case 0x11:
        return 0;
    case 0x12:
        return 0;
    }
    if (o->f1300 == 1) {
        max = 0x40;
    } else {
        max = 6;
    }
    if (count > max) {
        count = max;
    }
    val = 0;
    i = 0;
    prev = 0;
    run = 0;
    for (; i < count; i++) {
        if (DWC_RnkResGetRow(&info, i) != 0) {
            break;
        }
        if (o->f1300 == 2) {
            if (info.score == prev) {
                val |= 0x80000000;
                run++;
            } else {
                val = (val & 0x7fffffff) + run + 1;
                prev = info.score;
                run = 0;
            }
        } else {
            val = info.order;
        }
        Leaderboards_SetEntry((u8 *)o, i, &info, val);
    }
    if (o->f1300 <= 1) {
        base->f31 = 1;
    } else if (o->f1300 == 2) {
        r = GetId_0204ec54();
        if (r == 0) {
            r = 0;
        } else if (r == -1) {
            r = 0;
        }
        for (i = 0; i < 6; i++) {
            if (r == base[i].f2c.v) {
                base[i].f31 = 1;
                break;
            }
        }
    }
    t = base->f38;
    if (o->f1300 == 0 && ((base->f3c & 0x7fffffff) == 0 || t == 0)) {
        o->f1328 |= 1 << o->f1300;
    }
    if (o->f1300 <= 1) {
        for (k = 1; k < count; k++) {
            if (t < base[k].f38) {
                break;
            }
            if (t == base[k].f38) {
                break;
            }
        }
        if (k - 1 > 0) {
            UnkEnt_0204ec54 cp = base[0];
            MIi_CpuCopy32(&base[1], &base[0], (k - 1) * sizeof(UnkEnt_0204ec54));
            base[k - 1] = cp;
        }
        {
            int n = k - 1;
            u32 pv;
            u32 rn;
            u32 j;
            UnkEnt_0204ec54 *e;
            o->f1318 = base[n].f3c & 0x7fffffff;
            if (base->f30 != 0) {
                val = base[n].f3c - n - 1;
            } else {
                val = base[n].f3c - n - 2;
            }
            pv = 0;
            rn = 0;
            for (j = 0; j < count; j++) {
                e = &base[j];
                if (pv == e->f38) {
                    val |= 0x80000000;
                    rn++;
                    if (j != 0) {
                        base[j - 1].f3c = val;
                    }
                } else {
                    val = (val & 0x7fffffff) + rn + 1;
                    pv = e->f38;
                    rn = 0;
                }
                e->f3c = val;
            }
        }
    }
    run = 0;
    for (i = 0; i < count; i++) {
        if (base[i].f3c & 0x80000000) {
            run++;
        } else if (run != 0) {
            qsort(&base[i - run], run, sizeof(UnkEnt_0204ec54), (UnkCmp_020e2a58)LeaderboardEntry_CompareLastUpdate);
            run = 0;
        }
    }
    for (i = 0; i < count; i++) {
        LeaderboardEntry_SetRankText((LeaderboardEntry *)&base[i], base[i].f3c & 0x7fffffff);
    }
    return count;
}
#pragma thumb reset
#pragma opt_dead_assignments reset

#pragma thumb on
void Leaderboards_SetEntry(u8 *o, s32 idx, DWCRnkData *p, u32 val) {
    UnkEnt_0204f068 *e;
    UnkEnt_0204f068 *base;
    LeaderboardRecord *q;
    u32 t;
    u32 crc;
    char *name;

    if (*(s32 *)(o + 0x1300) == 0) {
        base = (UnkEnt_0204f068 *)o;
    } else if (*(s32 *)(o + 0x1300) == 1) {
        base = (UnkEnt_0204f068 *)(o + 0x180);
    } else if (*(s32 *)(o + 0x1300) == 2) {
        base = (UnkEnt_0204f068 *)(o + 0x1180);
    } else {
        base = (UnkEnt_0204f068 *)NULL;
    }
    e = &base[idx];
    e->f3c = val;
    LeaderboardEntry_SetRankText((LeaderboardEntry *)e, val & 0x7fffffff);
    e->f2c = p->pid;
    e->f38 = (u32)p->score;
    t = (u32)p->score;
    OS_SPrintf(e->f1a, data_02108474, t / 3600, t / 60 - t / 3600 * 60, (t % 60) * 100 / 60);
    e->f34 = p->lastUpdate;
    q = (LeaderboardRecord *)p->userData;
    crc = MATH_CalcChecksum8(((u8 *)&q->name), 0x1c);
    name = e->f0f;
    if (q->checksum != crc) {
        OS_SPrintf(name, data_021086a4, p->pid);
        e->f0 = 0;
        e->f30 = 0;
        return;
    }
    q->name[11] = 0;
    OS_SPrintf(name, data_021086a8, String_WideToNarrow((const u16 *)((u8 *)&q->name)));
    if ((s32)q->character < 0x14) {
        e->f0 = (s32)q->character;
    }
    e->f30 = 1;
    (o + 0x1334)[*(s32 *)(o + 0x1300)]++;
}

BOOL Leaderboards_RequestTable(UnkStruct_0204f168 *o, s32 idx, s32 force) {
    if (o->f1330 != 0) {
        return FALSE;
    }
    if (idx >= 3) {
        return FALSE;
    }
    if (idx != o->mode || force == 1) {
    o->mode = idx;
    o->f1334[idx] = 0;
    if (o->mode == 2 && SaveData_IsTimeTrialCompleted((*(UnkG_0204f168 * *)&gGameData)->f174, o->f1308)) {
        Leaderboards_RequestOrder((Leaderboards *)o, o->f1308, o->f1314);
    } else {
        Leaderboards_RequestScores((Leaderboards *)o, o->f1308, o->f1314, o->f1338[o->mode], 6);
    }
    return TRUE;
    }
    return FALSE;
}

static inline LeaderboardEntry *GetTable(Leaderboards *o) {
    if (o->type == 0) {
        return (LeaderboardEntry *)o;
    } else if (o->type == 1) {
        return (LeaderboardEntry *)((u8 *)o + 0x180);
    } else if (o->type == 2) {
        return (LeaderboardEntry *)((u8 *)o + 0x1180);
    }
    return (LeaderboardEntry *)NULL;
}

static inline s32 GetCount(Leaderboards *o) {
    switch (o->type) {
    case 1:
        return 0x40;
    case 0:
    case 2:
        return 6;
    }
    return 0;
}

static inline s32 FindSel(Leaderboards *o) {
    LeaderboardEntry *tab = GetTable(o);
    s32 n = GetCount(o);
    s32 i;
    for (i = 0; i < n; i++) {
        if (tab[i].isOwn != 0) {
            return i;
        }
    }
    return -1;
}

s32 Leaderboards_GetOwnRow(Leaderboards *o) {
    s32 i = FindSel(o);
    if (i == -1) {
        return -1;
    }
    if (GetTable(o)[i].isValid == 0) {
        return -1;
    }
    if (o->type == 1) {
        s32 lo = o->page * 6;
        s32 hi = (o->page + 1) * 6;
        if (i < lo) {
            return -1;
        }
        if (i >= hi) {
            return -1;
        }
        return i - lo;
    }
    return i;
}

s8 Text_ToPrintableChar(u32 c, BOOL flag)
{
    int i;
    if (c >= 0xe000 && c <= 0xe03f)
        return 0x3f;
    if (c >= 0x2000 && c <= 0x3100)
        return 0x3f;
    if (c >= 0xff00)
        return 0x3f;
    for (i = 0; i < 11; i++) {
        if (c == kUnprintableChars[i])
            return 0x3f;
    }
    if ((u8)c == 0)
        return 0;
    if (c >= 0x20 && c <= 0x7f && flag) {
        if (((BOOL (*)(void *, BOOL, u32))UiFontList_FindGlyph)(gUiFonts, flag, c))
            return (s8)c;
    }
    return 0x3f;
}

s8 *Text_ToPrintableAscii(const u16 *s)
{
    BOOL flag = ((BOOL (*)(void *))UiFontList_FindFont)(gUiFonts);
    s8 *p = sPrintableText;
    MIi_CpuClearFast(0, p, 0x20);
    do {
        *p = Text_ToPrintableChar(*s++, flag);
    } while (*p++ != 0);
    *p = 0;
    return sPrintableText;
}

s8 *Text_NarrowUtf16(const u16 *s)
{
    s8 *p = sNarrowText;
    MIi_CpuClearFast(0, p, 0x20);
    do {
        *p = *s++;
    } while (*p++ != 0);
    *p = 0;
    return sNarrowText;
}

u32 Text_ExpandUtf8(const u8 *src, u16 *dst, u32 n)
{
    U16x3 keys = kUtf8Codes;
    U16x3 out = kUtf8Chars;
    U32x3 skip = kUtf8ExtraBytes;
    u32 i;
    u32 j = 0;
    u16 code;
    u32 k;
    for (i = 0; i < n; i++, j++) {
        dst[j] = src[i];
        if (dst[j] == 0)
            break;
        code = (u16)((src[i] << 8) + src[i + 1]);
        for (k = 0; k < 3; k++) {
            if (code == keys.v[k]) {
                dst[j] = out.v[k];
                i += skip.v[k];
                break;
            }
        }
    }
    dst += n;
    *dst = 0;
    return i;
}

void ScriptNet_StartWirelessGuest(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c));
    if (t0 == 0) {
        NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
        ((s32 (*)(...))NetSession_Reset)();
        s32 t1 = NetManager_StartClientLink((UnkMgr_w11 *)(*(u32 *)data_027e018c));
        if (t1 != 0) {
            ScriptVariant_SetInt(((u8 *)p1 + 0x14), 1);
            return;
        }
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

void ScriptNet_StartWirelessHost(void *unused, u8 *o)
{
    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 0) {
        NetSession_Reset((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
        if (NetManager_StartHostLink((UnkMgr_w11 *)(*(void * *)data_027e018c), 1, 4)) {
            ((u8 * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c))[0x31d7] = 0;
            (*(u8 * *)&gFrontEnd)[0x78c] = 1;
            ScriptVariant_SetInt(o + 0x14, 1);
            return;
        }
    }
    ScriptVariant_SetInt(o + 0x14, 0);
}

void ScriptNet_StartWfc(void *unused, u8 *o)
{
    UnkArgs_0204f514 args;
    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 0) {
        u8 *q;
        u8 *a;
        NetSession_Reset((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
        q = (*(u8 * *)&gGameData) + 0x118;
        a = 0;
        if (q != 0)
            a = q + 0x154;
        args.a = a;
        args.b = (*(u8 * *)&gGameData) + 0x2ac;
        args.c = 0x40;
        args.d = (*(u8 * *)&gGameData) + 0x5cc;
        args.e = 0x14;
        if (NetManager_StartWfcLink((UnkMgr_w11 *)(*(void * *)data_027e018c), (u32)&args)) {
            ScriptVariant_SetInt(o + 0x14, 1);
            return;
        }
    }
    ScriptVariant_SetInt(o + 0x14, 0);
}

void ScriptNet_RunWfcUtility(void) {
    u32 t0 = *(u32 *)((u8 *)&gPad);
    Pad_DisableTouch((u8 *)t0);
    u16 t1 = *(volatile u16 *)0x4000304;
    u32 t2 = *(u32 *)data_027e018c;
    NetManager_RunWfcUtility((void **)t2);
    u16 t3 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 1;
    ((s32 (*)(...))OS_EnableInterrupts)(1);
    u32 t4 = *(u32 *)((u8 *)&gPad);
    Pad_EnableTouch((Pad *)t4);
    *(u32 *)((u8 *)&gFrontEndEntryPoint) = 2;
    *(u32 *)((u8 *)&gFrontEndEntryOption) = 0;
    ((s32 (*)(...))MainLoop_SetNextState)(2, ((u8 *)&gFrontEndEntryOption), 0);
}

void ScriptNet_Stop(void) {
    NetManager_Stop((u8 *)(*(u32 *)data_027e018c));
}

void ScriptNet_ResetSession(void) {
    NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    ((s32 (*)(...))NetSession_Reset)();
    NetManager_ClearEvents((UnkStruct_02043124 *)(*(u32 *)data_027e018c));
}

void ScriptNet_LeaveHost(void) {
    s32 t0 = NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c));
    if (t0 == 2) {
        NetManager_GetClientLink((u8 *)(*(u32 *)data_027e018c));
        ((s32 (*)(...))WirelessClientLink_RequestDisconnect)();
    }
}

void ScriptNet_RequestMatch(void *o, UnkArg_0204f634 *arg) {
    UnkMsg3_0204f634 m0;
    UnkMsg8_0204f634 m1;
    UnkMsg8_0204f634 m2;
    u32 m3;
    UnkPkt_0204f634 *pkt;

    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) != 3) {
        return;
    }
    pkt = arg->pkt;
    switch (pkt->type) {
    case 0:
        m0.a = 4;
        m0.b = 2;
        m0.c = 0xb4;
        NetSession_Reset((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
        WfcLink_RequestAnybodyMatch(NetManager_GetWfcLink((u8 *)(*(void * *)data_027e018c)), (s32)&m0);
        break;
    case 1:
    case 2:
    case 3:
        m1.a = 4;
        m1.b = 2;
        m1.c = 0xb4;
        m1.d = 0;
        m1.e = 0;
        NetSession_Reset((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
        WfcLink_RequestFriendMatch(NetManager_GetWfcLink((u8 *)(*(void * *)data_027e018c)), (s32)&m1);
        break;
    case 4:
        m2.a = 4;
        m2.b = 2;
        m2.c = 0xb4;
        m2.d = 0;
        m2.e = 0;
        NetSession_Reset((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
        WfcLink_RequestHostGame(NetManager_GetWfcLink((u8 *)(*(void * *)data_027e018c)), (s32)&m2);
        break;
    case 5:
        if (arg->len > 1) {
            m3 = pkt->val;
            NetSession_Reset((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
            WfcLink_RequestJoinFriend(NetManager_GetWfcLink((u8 *)(*(void * *)data_027e018c)), (s32)&m3);
        }
        break;
    }
}

void ScriptNet_GetMatchMode(void *p0, UnkObj_0204f714 *p1) {
    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3) {
        u32 v = ((UnkStruct_0204f714 * (*)(void *))NetManager_GetWfcLink)((*(void * *)data_027e018c))->f31a8;
        ScriptVariant_SetInt(p1->f14, v);
    }
}

void ScriptNet_GetMatchState(void *unused, u8 *o)
{
    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3) {
        if (NetLink_GetState((u8 *)NetManager_GetWfcLink((u8 *)(*(void * *)data_027e018c))) == 6 &&
            ((u8 *)NetManager_GetWfcLink((u8 *)(*(void * *)data_027e018c)))[0x31b6] == 0) {
            ScriptVariant_SetInt(o + 0x14, DWC_GetMatchState());
            return;
        }
        ScriptVariant_SetInt(o + 0x14, 0);
    }
}

void ScriptNet_GetConnectedHostCount(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c));
    if (t0 == 3) {
        s32 t1 = DWC_GetNumConnectionHost();
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), t1);
    }
}

void ScriptNet_GetErrorCode(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)&gFrontEnd);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)(...))NetStatus_GetErrorCode)(t0);
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), t1);
    }
}

void ScriptNet_GetErrorType(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)&gFrontEnd);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)(...))NetStatus_GetErrorType)(t0);
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), t1);
    }
}

void ScriptNet_IsMatchError(s32 p0, s32 p1) {
    s32 t0 = NetStatus_IsMatchError();
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_HasWfcFailed(void *p0, UnkObj_0204f808 *p1) {
    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3) {
        u8 v = ((UnkStruct_0204f808 * (*)(void *))NetManager_GetWfcLink)((*(void * *)data_027e018c))->f31b6;
        ScriptVariant_SetInt(p1->f14, v);
    }
}

void ScriptNet_GetErrorTextKey(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)&gFrontEnd);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)(...))NetStatus_GetErrorTextKey)(t0);
        ScriptVariant_SetUint(((u8 *)p1 + 0x14), t1);
    }
}

void ScriptNet_LeaveMatch(void) {
    s32 t0 = NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c));
    if (t0 == 3) {
        NetManager_GetWfcLink((u8 *)(*(u32 *)data_027e018c));
        ((s32 (*)(...))WfcLink_RequestLeaveMatch)();
    }
}

void ScriptNet_Update(void) {
    s32 t0 = *(u32 *)((u8 *)&gFrontEnd);
    if (t0 != 0) {
        FrontEnd_UpdateNetGames((FrontEnd *)t0);
    }
}

void ScriptNet_OnEvent(void *unused, UnkMsg_0204f888 *msg) {
    ScriptVariant arr;
    u32 x;
    u32 y;
    ScriptVariant v1;
    ScriptVariant v6;
    ScriptVariant v7;
    ScriptVariant v11a;
    ScriptVariant v11b;
    ScriptVariant v10;
    ScriptVariant v4;
    ScriptVariant v13;
    ScriptVariant t0;
    ScriptVariant t1;
    ScriptVariant t2;
    ScriptVariant v0;
    ScriptVariant v5;
    UnkObj_0204f888 *o;
    u8 c;
    u32 i;
    BOOL found;

    o = (*(UnkG_0204f888 *)gLeaderboardTimes).f4;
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
            o->f1348 = Hash_Lookup2((const u8 *)data_021084e4, strlen(data_021084e4), 0x04c11db7);
            break;
        }
    }
    switch (msg->f8) {
    case 1:
        v1.value = 0;
        v1.type = 2;
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_021086ac, strlen(data_021086ac), 0x04c11db7), (s32)&v1);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v1);
        return;
    case 6:
        c = *(u8 *)&msg->fc;
        RaceResults_AddWinPlayer((RaceResults *)(*(void * *)&gRaceResults), c);
        RaceResults_SetWins((RaceResults *)(*(void * *)&gRaceResults), c, ((UnkPlayer_0204f888 * (*)(void *, u32, s32))FrontEnd_GetPlayerData)((*(void * *)&gFrontEnd), c, 1)->f14);
        v6.value = 0;
        v6.type = 2;
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_021086d0, strlen(data_021086d0), 0x04c11db7), (s32)&v6);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v6);
        return;
    case 7:
        c = *(u8 *)&msg->fc;
        RaceResults_AddWinPlayer((RaceResults *)(*(void * *)&gRaceResults), c);
        RaceResults_SetWins((RaceResults *)(*(void * *)&gRaceResults), c, ((UnkPlayer_0204f888 * (*)(void *, u32, s32))FrontEnd_GetPlayerData)((*(void * *)&gFrontEnd), c, 1)->f14);
        v7.value = 0;
        v7.type = 2;
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_021086e8, strlen(data_021086e8), 0x04c11db7), (s32)&v7);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v7);
        return;
    case 11:
        RaceResults_RemoveWinPlayer((RaceResults *)(*(void * *)&gRaceResults), *(u8 *)&msg->fc);
        found = FALSE;
        v11a.value = 0;
        v11a.type = 2;
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_02108700, strlen(data_02108700), 0x04c11db7), (s32)&v11a);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v11a);
        for (i = 0; i < 4; i++) {
            if (i != NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c))) && NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), i)) {
                found = TRUE;
            }
        }
        if (found) {
            return;
        }
        v11b.value = 0;
        v11b.type = 2;
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_02108718, strlen(data_02108718), 0x04c11db7), (s32)&v11b);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v11b);
        return;
    case 10:
        RaceResults_ClearWinPlayers((RaceResults *)(*(void * *)&gRaceResults));
        v10.value = 0;
        v10.type = 2;
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_02108734, strlen(data_02108734), 0x04c11db7), (s32)&v10);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v10);
        return;
    case 4:
        v4.value = 0;
        v4.type = 2;
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_02108754, strlen(data_02108754), 0x04c11db7), (s32)&v4);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v4);
        return;
    case 13:
        NetStatus_SetError(msg->fc, msg->f10);
        v13.value = 0;
        v13.type = 2;
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_02108774, strlen(data_02108774), 0x04c11db7), (s32)&v13);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v13);
        RaceResults_ClearWinPlayers((RaceResults *)(*(void * *)&gRaceResults));
        return;
    case 15:
        arr.value = 0;
        arr.type = 0;
        x = 0;
        y = 0;
        MI_CpuCopy8(&msg->fc, &x, 4);
        MI_CpuCopy8(&msg->f10, &y, 4);
        ((void (*)(void *, ScriptVariant *, s32))ScriptArrayType_CreateArray)(((u8 *)&gScriptArrayType), &arr, 2);
        t0.value = x;
        t0.type = 2;
        ((void (*)(void *, ScriptVariant *, s32, ScriptVariant *))ScriptArrayType_SetAt)(((u8 *)&gScriptArrayType), &arr, 0, &t0);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&t0);
        t1.value = y;
        t1.type = 2;
        ((void (*)(void *, ScriptVariant *, s32, ScriptVariant *))ScriptArrayType_SetAt)(((u8 *)&gScriptArrayType), &arr, 1, &t1);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&t1);
        ((void (*)(ScriptVariant *, ScriptVariant *))ScriptVariant_ctorCopy)(&t2, &arr);
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_02108794, strlen(data_02108794), 0x04c11db7), (s32)&t2);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&t2);
        RaceResults_ClearWinPlayers((RaceResults *)(*(void * *)&gRaceResults));
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&arr);
        return;
    case 0:
        v0.value = 0;
        v0.type = 2;
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_021087b0, strlen(data_021087b0), 0x04c11db7), (s32)&v0);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v0);
        return;
    case 5:
        v5.value = 0;
        v5.type = 2;
        FrontEnd_PostEvent((s32)(*(void * *)&gFrontEnd), Hash_Lookup2((const u8 *)data_021087d0, strlen(data_021087d0), 0x04c11db7), (s32)&v5);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v5);
        return;
    case 8:
        FriendKeyExchange_OnFriendData((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)) + 0x440, (NetFriendDataEvent *)msg);
        return;
    }
}

void ScriptNet_DispatchEvents(void) {
    NetManager_DispatchEvents((u8 *)(*(u32 *)data_027e018c), 0, (UnkCb_020430ec)(u32)ScriptNet_OnEvent);
}

void ScriptNet_GetEvents(u8 *a, UnkReq_0204fc90 *o)
{
    ScriptVariant s;
    s.value = 0;
    s.type = 0;
    if (FrontEnd_GetEvents(gFrontEnd, &s)) {
        ScriptVariant_Assign(o->f14, (u8 *)&s);
    } else if (o->f10 > 0 && *o->fc == 1) {
        *(s32 *)(a + 0x24) = 2;
        ScriptVariant_SetInt(o->f14, 0);
    } else {
        ScriptVariant_Assign(o->f14, ((u8 *)&kScriptNil));
    }
    ScriptVariant_dtor((s32)&s);
}

void ScriptNet_KeepEvents(void) {
    FrontEnd_SetClearEvents(*(u32 *)((u8 *)&gFrontEnd), 0);
}

void ScriptNet_SetSyncState(s32 p0, u8 *p1) {
    FrontEnd_SetSyncState(*(u32 *)((u8 *)&gFrontEnd), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void ScriptNet_GetSyncState(s32 p0, s32 p1) {
    s32 t0 = FrontEnd_GetSyncState(*(u32 *)((u8 *)&gFrontEnd));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_GetPlayerSyncState(s32 p0, u8 *p1) {
    s32 t0 = FrontEnd_GetPlayerSyncState(*(u32 *)((u8 *)&gFrontEnd), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_IsSynced(s32 p0, s32 p1) {
    s32 t0 = FrontEnd_IsSynced(*(u32 *)((u8 *)&gFrontEnd));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_HaveOthersReachedSyncState(s32 p0, s32 p1) {
    s32 t0 = FrontEnd_HaveOthersReachedSyncState((FrontEnd *)*(u32 *)((u8 *)&gFrontEnd));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_GetPlayerCount(void *unused, u8 *o)
{
    u32 n = 0;
    u32 i;
    if (NetManager_GetSession((u8 *)(*(void * *)data_027e018c)) != 0) {
        for (i = 0; i < 4; i++) {
            if (i == NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c))) ||
                NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), i))
                n++;
        }
    }
    ScriptVariant_SetUlong(o + 0x14, n);
}

void ScriptNet_GetLinkType(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_GetLinkState(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetLinkState((u8 *)(*(u32 *)data_027e018c));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_GetLinkLevel(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetLinkLevel((u8 *)(*(u32 *)data_027e018c));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_IsEntryClosed(void *unused, u8 *o)
{
    switch (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c))) {
    case 3:
        ScriptVariant_SetInt(o + 0x14, ((s32 (*)(void *))WfcLink_IsMatchSuspended)((void *)NetManager_GetWfcLink((u8 *)(*(void * *)data_027e018c))));
        break;
    case 1:
        ScriptVariant_SetInt(o + 0x14, WirelessHostLink_IsEntryClosed(NetManager_GetHostLink((u8 *)(*(void * *)data_027e018c))));
        break;
    }
}

void ScriptNet_IsJoined(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)(...))FrontEnd_IsLocalPlayerJoined)(*(u32 *)((u8 *)&gFrontEnd));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_GetHostCount(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)&gFrontEnd);
    if (t0 != 0) {
        ((s32 (*)(...))ScriptVariant_SetUlong)(((u8 *)p1 + 0x14), *(u32 *)t0, t0);
    }
}

static inline void Get(UnkArg_0204fea8 *a, u32 *t) { *t = a->type[1]; }
static inline void MakeVar(ScriptVariant *v, UnkArg_0204fea8 *a) {
    s32 type; Get(a, (u32 *)&type);
    (*(H_0204fea8 *)&v->value).v = a->val[1];
    v->type = type;
    ((void (*)(H_0204fea8, s32))ScriptValue_AddRef)((*(H_0204fea8 *)&v->value), type);
}

void ScriptNet_GetHostInfo(void *unused, UnkArg_0204fea8 *req) {
    ScriptVariant res;
    ScriptVariant t0;
    ScriptVariant t1;
    ScriptVariant v_c;
    ScriptVariant v_d;
    ScriptVariant v_e;
    ScriptVariant v_f;
    ScriptVariant v_g;
    ScriptVariant v_h;
    ScriptVariant v_i;
    ScriptVariant v_j;
    ScriptVariant v_ec;
    ScriptVariant v_ed;
    ScriptVariant v_ee;
    ScriptVariant v_ef;
    ScriptVariant v_eg;
    ScriptVariant v_eh;
    ScriptVariant v_ei;
    ScriptVariant v_ej;
    u32 id;
    u32 a;
    u32 b;
    UnkRec_0204fea8 *rec;
    UnkArr_0204fea8 *p;
    s32 n;
    u32 k;

    if (gFrontEnd == 0) {
        return;
    }
    id = req->val[0];
    MakeVar(&t0, req);
    ScriptArrayType_GetLength((s32)((u8 *)&gScriptArrayType), (u8 *)&t0);
    ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&t0);
    MakeVar(&t1, req);
    ScriptVariant_ctorCopy(&res, ScriptArrayType_GetAt(((u8 *)&gScriptArrayType), (UnkTab_0206cf10 **)&t1, 1));
    ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&t1);
    p = (UnkArr_0204fea8 *)(*(H_0204fea8 *)&res.value).v;
    a = FrontEnd_GetHostId((u8 *)gFrontEnd, id);
    b = FrontEnd_IsHostEntryClosed((u8 *)gFrontEnd, id);
    rec = (UnkRec_0204fea8 *)FrontEnd_GetHostGameInfo((u8 *)gFrontEnd, id);
    if (rec != 0) {
        MI_CpuCopy8(Text_NarrowUtf16((const u16 *)rec), p->f8, 0xc);
        MakeVar(&v_c, req);
        (*(H_0204fea8 *)&v_d.value).v = a;
        v_d.type = 3;
        ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&v_c, 0, (s32)&v_d);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_d);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_c);
        n = 0;
        MakeVar(&v_e, req);
        (*(H_0204fea8 *)&v_f.value).v = b;
        v_f.type = 2;
        ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&v_e, 4, (s32)&v_f);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_f);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_e);
        for (k = 0; k < 4; k++) {
            if (rec[0].name[k * 11] != 0) {
                n++;
            }
        }
        MakeVar(&v_g, req);
        (*(H_0204fea8 *)&v_h.value).v = n;
        v_h.type = 3;
        ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&v_g, 2, (s32)&v_h);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_h);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_g);
        MakeVar(&v_i, req);
        (*(H_0204fea8 *)&v_j.value).v = rec->f5a;
        v_j.type = 2;
        ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&v_i, 3, (s32)&v_j);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_j);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_i);
    } else {
        MakeVar(&v_ec, req);
        (*(H_0204fea8 *)&v_ed.value).v = a;
        v_ed.type = 3;
        ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&v_ec, 0, (s32)&v_ed);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_ed);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_ec);
        MakeVar(&v_ee, req);
        (*(H_0204fea8 *)&v_ef.value).v = b;
        v_ef.type = 2;
        ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&v_ee, 4, (s32)&v_ef);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_ef);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_ee);
        MakeVar(&v_eg, req);
        (*(H_0204fea8 *)&v_eh.value).v = 0;
        v_eh.type = 2;
        ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&v_eg, 2, (s32)&v_eh);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_eh);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_eg);
        MakeVar(&v_ei, req);
        (*(H_0204fea8 *)&v_ej.value).v = 0;
        v_ej.type = 2;
        ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&v_ei, 3, (s32)&v_ej);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_ej);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v_ei);
    }
    ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&res);
}

void ScriptNet_CloseEntry(void)
{
    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 1) {
        WirelessHostLink_RequestCloseEntry(NetManager_GetHostLink((u8 *)(*(void * *)data_027e018c)));
        WirelessHostLink_RequestUpdateGameInfo(NetManager_GetHostLink((u8 *)(*(void * *)data_027e018c)));
    } else if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3) {
        WfcLink_RequestSuspendMatch(NetManager_GetWfcLink((u8 *)(*(void * *)data_027e018c)));
    }
}

void ScriptNet_OpenEntry(void)
{
    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 1) {
        WirelessHostLink_RequestOpenEntry(NetManager_GetHostLink((u8 *)(*(void * *)data_027e018c)));
        WirelessHostLink_RequestUpdateGameInfo(NetManager_GetHostLink((u8 *)(*(void * *)data_027e018c)));
    } else if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3) {
        WfcLink_RequestResumeMatch(NetManager_GetWfcLink((u8 *)(*(void * *)data_027e018c)));
    }
}

void ScriptNet_JoinHost(s32 p0, u8 *p1) {
    FrontEnd_ConnectToHost((UnkStruct_0204a4f4 *)*(u32 *)((u8 *)&gFrontEnd), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void ScriptNet_IsPlayerActive(s32 p0, u8 *p1) {
    s32 t0 = NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    if (t0 != 0) {
        s32 t1 = NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
        s32 t2 = NetSession_IsPlayerActive(t1, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
        if (t2 != 0) {
            ScriptVariant_SetInt(((u8 *)p1 + 0x14), 1);
            return;
        }
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
        return;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

void ScriptNet_GetLocalPlayer(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    if (t0 != 0) {
        NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
        s32 t1 = ((s32 (*)(...))NetSession_GetLocalPlayer)();
        ScriptVariant_SetUlong(((u8 *)p1 + 0x14), t1);
        return;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

void ScriptNet_InitDwc(s32 p0, s32 p1) {
    s32 t0 = NetManager_InitDwc(*(u32 *)data_027e018c);
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_ClearDwcInitResult(void) {
    NetManager_ClearDwcInitResult(*(u32 *)data_027e018c);
}

void ScriptNet_HasWfcProfile(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)(...))DWC_CheckHasProfile)((*(u32 *)((u8 *)&gGameData) + 0x26c), *(u32 *)((u8 *)&gGameData));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_IsValidConsole(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)(...))DWC_CheckValidConsole)((*(u32 *)((u8 *)&gGameData) + 0x26c), *(u32 *)((u8 *)&gGameData));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptNet_GetPlayerName(void *unused, UnkReq_02050260 *o)
{
    UnkOut_02050260 *out = o->fc->f0;
    if (NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), (*(UnkArgs_02050260 **)((u8 *)o + 0xc))->f4)) {
        u16 *name = (u16 *)NetSession_GetPlayerName(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), (*(UnkArgs_02050260 **)((u8 *)o + 0xc))->f4);
        if (*name != 0) {
            MI_CpuCopy8(Text_NarrowUtf16(name), out->f8, 0xc);
            return;
        }
        OS_SPrintf(out->f8, data_021087f0);
        return;
    }
    OS_SPrintf(out->f8, data_021087f0);
}

void ScriptNet_ResetPlayers(void) {
    s32 t0 = *(u32 *)((u8 *)&gFrontEnd);
    if (t0 != 0) {
        FrontEnd_ResetPlayers((FrontEnd *)t0);
    }
}

void ScriptNet_unk_020502d0(void) {
    NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    s32 t0 = ((s32 (*)(...))NetSession_GetLocalPlayer)();
    s32 t1 = FrontEnd_GetPlayerData((FrontEnd *)*(u32 *)((u8 *)&gFrontEnd), t0, 1);
    if (t1 != 0) {
        s32 t2 = ((s32 (*)(...))SaveData_GetOwnedTrackBits)((*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)((u8 *)&gGameData));
        *(u8 *)((u8 *)t1 + 0xb) = *(u8 *)t2;
        *(u8 *)((u8 *)t1 + 0xc) = *(u8 *)((u8 *)t2 + 0x1);
        *(u8 *)((u8 *)t1 + 0xd) = *(u8 *)((u8 *)t2 + 0x2);
    }
}

void ScriptNet_SetOwnedTracks(void) {
    NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    s32 t0 = ((s32 (*)(...))NetSession_GetLocalPlayer)();
    s32 t1 = FrontEnd_GetPlayerData((FrontEnd *)*(u32 *)((u8 *)&gFrontEnd), t0, 1);
    if (t1 != 0) {
        s32 t2 = ((s32 (*)(...))SaveData_GetOwnedTrackBits)((*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)((u8 *)&gGameData));
        *(u8 *)((u8 *)t1 + 0xe) = *(u8 *)t2;
        *(u8 *)((u8 *)t1 + 0xf) = *(u8 *)((u8 *)t2 + 0x1);
        *(u8 *)((u8 *)t1 + 0x10) = *(u8 *)((u8 *)t2 + 0x2);
    }
}

void ScriptNet_unk_02050360(void *unused, UnkReq_02050360 *o)
{
    UnkArgs_02050360 *a;
    s32 ok;
    u32 i;
    void *x;
    u32 id;
    a = o->fc;
    ok = 1;
    x = a->f0;
    if (o->f10 > 1) {
        id = a->f4;
        if (NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), id)) {
            u8 *p = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, id, 1);
            if (p != 0 && !SaveData_GetBit((*(u8 * *)&gGameData) + 0x174, (s32)x, p + 0xb))
                ok = 0;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), i)) {
                u8 *p = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, i, 1);
                if (p != 0 && !SaveData_GetBit((*(u8 * *)&gGameData) + 0x174, (s32)x, p + 0xb))
                    ok = 0;
            }
        }
    }
    ScriptVariant_SetInt(o->f14, ok);
}

void ScriptNet_IsTrackOwned(void *unused, UnkReq_0205040c *o)
{
    UnkArgs_0205040c *a;
    s32 ok;
    u32 i;
    void *x;
    u32 id;
    a = o->fc;
    ok = 1;
    x = a->f0;
    if (o->f10 > 1) {
        id = a->f4;
        if (NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), id)) {
            u8 *p = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, id, 1);
            if (p != 0 && !SaveData_GetBit((*(u8 * *)&gGameData) + 0x174, (s32)x, p + 0xe))
                ok = 0;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), i)) {
                u8 *p = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, i, 1);
                if (p != 0 && !SaveData_GetBit((*(u8 * *)&gGameData) + 0x174, (s32)x, p + 0xe))
                    ok = 0;
            }
        }
    }
    ScriptVariant_SetInt(o->f14, ok);
}
#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

#pragma thumb on
void ScriptNet_PickRandomSeed(void)
{
    u32 me;
    u32 i = 0;
    for (; i < 4; i++) {
        me = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
        if (NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), i) && i == me) {
            u32 r;
            r = Rand32_w13(&gRandom, 0x80);
            ((u8 * (*)(void *, u32, s32))FrontEnd_GetPlayerData)(gFrontEnd, me, 1)[5] = (u8)((r & 0x7f) | 0x80);
            return;
        }
    }
}
#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_GetRandomSeed(void *unused, UnkReq_w14 *o)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        if (NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), i)) {
            UnkPlayer_w14 *p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, i, 1);
            u8 b = p->f5;
            if (b & 0x80) {
                ScriptVariant v;
                v.value = (u8)(b & 0x7f);
                v.type = 2;
                ScriptVariant_Assign(o->f14, (u8 *)&v);
                ScriptVariant_dtor((s32)&v);
                return;
            }
        }
    }
}
#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_SetMode(void *unused, UnkReq_w14 *o)
{
    UnkPlayer_w14 *p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c))), 1);
    if (p != 0)
        p->f9_hi = (u8)*o->fc;
}
#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_GetMode(void *unused, UnkReq_w14 *o)
{
    u32 idx;
    UnkPlayer_w14 *p;
    if (o->f10 > 0)
        idx = *o->fc;
    else
        idx = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, idx, 1);
    if (p != 0)
        ScriptVariant_SetInt(o->f14, p->f9_hi);
}

void ScriptNet_SetCharacter(s32 p0, u8 *p1) {
    NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    s32 t0 = ((s32 (*)(...))NetSession_GetLocalPlayer)();
    s32 t1 = FrontEnd_GetPlayerData((FrontEnd *)*(u32 *)((u8 *)&gFrontEnd), t0, 1);
    if (t1 != 0) {
        *(u8 *)((u8 *)t1 + 0x6) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    }
}

#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_GetCharacter(void *unused, UnkReq_w14 *o)
{
    u32 idx;
    UnkPlayer_w14 *p;
    if (o->f10 > 0)
        idx = *o->fc;
    else
        idx = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, idx, 1);
    if (p != 0)
        ScriptVariant_SetInt(o->f14, p->f6);
}

void ScriptNet_SetTrackVote(s32 p0, u8 *p1) {
    NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    s32 t0 = ((s32 (*)(...))NetSession_GetLocalPlayer)();
    s32 t1 = FrontEnd_GetPlayerData((FrontEnd *)*(u32 *)((u8 *)&gFrontEnd), t0, 1);
    if (t1 != 0) {
        *(u8 *)((u8 *)t1 + 0x7) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    }
}

#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_GetTrackVote(void *unused, UnkReq_w14 *o)
{
    u32 idx;
    UnkPlayer_w14 *p;
    if (o->f10 > 0)
        idx = *o->fc;
    else
        idx = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, idx, 1);
    if (p != 0)
        ScriptVariant_SetInt(o->f14, p->f7);
}

void ScriptNet_SetVoted(s32 p0, u8 *p1) {
    NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    s32 t0 = ((s32 (*)(...))NetSession_GetLocalPlayer)();
    s32 t1 = FrontEnd_GetPlayerData((FrontEnd *)*(u32 *)((u8 *)&gFrontEnd), t0, 1);
    if (t1 != 0) {
        s32 t2 = *(u8 *)((u8 *)t1 + 0xa);
        if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) == 0) {
            *(u8 *)((u8 *)t1 + 0xa) = (t2 & ~4);
            return;
        }
        *(u8 *)((u8 *)t1 + 0xa) = (4 | t2);
    }
}

#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_HasVoted(void *unused, UnkReq_w14 *o)
{
    u32 idx;
    UnkPlayer_w14 *p;
    if (o->f10 > 0)
        idx = *o->fc;
    else
        idx = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, idx, 1);
    if (p != 0)
        ScriptVariant_SetInt(o->f14, p->fa_b2);
}
#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_SetCharacterLocked(void *unused, UnkReq_w14 *o)
{
    u32 idx;
    UnkPlayer_w14 *p;
    if (o->f10 > 1)
        idx = o->fc[1];
    else
        idx = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, idx, 1);
    if (p != 0) {
        if (o->fc[0] == 0)
            p->fa_b3 = 0;
        else
            p->fa_b3 = 1;
    }
}
#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_IsCharacterLocked(void *unused, UnkReq_w14 *o)
{
    u32 idx;
    UnkPlayer_w14 *p;
    if (o->f10 > 0)
        idx = *o->fc;
    else
        idx = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, idx, 1);
    if (p != 0)
        ScriptVariant_SetInt(o->f14, p->fa_b3);
}

static inline void Get_ScriptNet_unk_02050818(UnkArg_02050818 *a, u32 *t) { *t = *a->type; }
static inline void MakeVar_ScriptNet_unk_02050818(ScriptVariant *v, UnkArg_02050818 *a) {
    s32 type; Get_ScriptNet_unk_02050818(a, (u32 *)&type);
    (*(H_02050818 *)&v->value).v = *a->val;
    v->type = type;
    ((void (*)(H_02050818, s32))ScriptValue_AddRef)((*(H_02050818 *)&v->value), type);
}

void ScriptNet_unk_02050818(s32 p0, UnkArg_02050818 *p1) {
    ScriptVariant a;
    ScriptVariant c;
    UnkPlayer_02050818 *pl;
    pl = (UnkPlayer_02050818 *)FrontEnd_GetPlayerData(gFrontEnd, NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c))), 1);
    if (pl != NULL) {
        MakeVar_ScriptNet_unk_02050818(&a, p1);
        pl->b = (u8)ScriptVariant_ToInt((const UnkVar_w15 *)ScriptArrayType_GetAt(((u8 *)&gScriptArrayType), (UnkTab_0206cf10 **)&a, 0));
        ScriptVariant_dtor((s32)&a);
        MakeVar_ScriptNet_unk_02050818(&c, p1);
        pl->a = (u8)ScriptVariant_ToInt((const UnkVar_w15 *)ScriptArrayType_GetAt(((u8 *)&gScriptArrayType), (UnkTab_0206cf10 **)&c, 1));
        ScriptVariant_dtor((s32)&c);
    }
}

static inline void Get_ScriptNet_unk_020508bc(UnkArg_020508bc *a, u32 *t) { *t = *a->type; }
static inline void MakeVar_ScriptNet_unk_020508bc(ScriptVariant *v, UnkArg_020508bc *a) {
    s32 type; Get_ScriptNet_unk_020508bc(a, (u32 *)&type);
    (*(H_020508bc *)&v->value).v = *a->val;
    v->type = type;
    ((void (*)(H_020508bc, s32))ScriptValue_AddRef)((*(H_020508bc *)&v->value), type);
}

void ScriptNet_unk_020508bc(s32 p0, UnkArg_020508bc *p1) {
    ScriptVariant a;
    ScriptVariant b;
    ScriptVariant c;
    ScriptVariant d;
    u32 id;
    UnkPlayer_020508bc *pl;
    if (p1->count > 1) {
        id = p1->val[1];
    } else {
        id = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    }
    pl = (UnkPlayer_020508bc *)FrontEnd_GetPlayerData(gFrontEnd, id, 1);
    if (pl != NULL) {
        MakeVar_ScriptNet_unk_020508bc(&a, p1);
        (*(H_020508bc *)&b.value).v = pl->b;
        b.type = 2;
        ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&a, 0, (s32)&b);
        ScriptVariant_dtor((s32)&b);
        ScriptVariant_dtor((s32)&a);
        MakeVar_ScriptNet_unk_020508bc(&c, p1);
        (*(H_020508bc *)&d.value).v = pl->a;
        d.type = 2;
        ScriptArrayType_SetAt((s32)((u8 *)&gScriptArrayType), (u8 *)&c, 1, (s32)&d);
        ScriptVariant_dtor((s32)&d);
        ScriptVariant_dtor((s32)&c);
    }
}

#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_SetLeader(void *self, UnkReq_w14 *r)
{
    u32 id = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    u32 v = (u8)r->fc[0] & 3;
    u8 *pl = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, id, 1);
    if (pl != NULL)
        pl[0xa] = (pl[0xa] & ~0xc0) | ((v << 30) >> 24);
    ((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)))[0x46c] = v;
}
#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_GetLeader(void *unused, UnkReq_w14 *o)
{
    s32 best = 0;
    u32 i;
    UnkPlayer_w14 *p;
    s32 v;
    if (o->f10 > 0) {
        i = o->fc[0];
        if (NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), i)) {
            p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, i, 1);
            if (p != 0)
                best = p->fa_hi;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), i)) {
                p = (UnkPlayer_w14 *)FrontEnd_GetPlayerData(gFrontEnd, i, 1);
                if (p != 0) {
                    v = p->fa_hi;
                    if (v > best)
                        best = v;
                }
            }
        }
    }
    ScriptVariant_SetInt(o->f14, best);
}

static inline void Get_ScriptNet_ClearArray(UnkArg_02050a4c *a, u32 *t) { *t = *a->type; }
static inline void MakeVar_ScriptNet_ClearArray(ScriptVariant *v, UnkArg_02050a4c *a) {
    s32 type; Get_ScriptNet_ClearArray(a, (u32 *)&type);
    (*(H_02050a4c *)&v->value).v = *a->val;
    v->type = type;
    ((void (*)(H_02050a4c, s32))ScriptValue_AddRef)((*(H_02050a4c *)&v->value), type);
}

void ScriptNet_ClearArray(s32 p0, UnkArg_02050a4c *p1) {
    ScriptVariant t;
    ScriptVariant u;
    s32 i;
    s32 n;
    MakeVar_ScriptNet_ClearArray(&t, p1);
    n = ScriptArrayType_GetLength((s32)((u8 *)&gScriptArrayType), (u8 *)&t);
    ScriptVariant_dtor((s32)&t);
    if (n > 0) {
        for (i = n - 1; i >= 0; i--) {
            MakeVar_ScriptNet_ClearArray(&u, p1);
            ScriptArrayType_RemoveAt(((u8 *)&gScriptArrayType), (UnkTab_0206cf6c **)&u, i);
            ScriptVariant_dtor((s32)&u);
        }
    }
}

#pragma thumb reset

/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */

#pragma thumb on
void ScriptNet_CountFriendsInSession(void *unused, UnkReq_w14 *o)
{
    s32 count = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), i)) {
            s32 id = NetSession_GetPlayerFriendId(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), i);
            u32 j;
            for (j = 0; j < 0x40; j++) {
                UnkEnt_02050aac *e = (UnkEnt_02050aac *)((*(u8 * *)&gGameData) + 0x5cc) + j;
                if (((BOOL (*)(void *))DWC_IsValidFriendData)((*(u8 * *)&gGameData) + 0x2ac + j * 0xc) && e->f10 == id) {
                    count++;
                    break;
                }
            }
        }
    }
    ScriptVariant_SetInt(o->f14, count);
}
#pragma thumb reset

