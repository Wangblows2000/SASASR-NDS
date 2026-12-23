// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkSess_0204e8e8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BOOL v3();
};

typedef struct {
    u8 pad[0x1300];
    u32 f1300;
    u32 f1304;
    u8 f1308;
    u8 f1309;
    u8 pad130a[2];
    u32 f130c;
    u32 f1310;
    u32 f1314;
    u8 pad1318[0x10];
    u32 f1328;
    u32 f132c;
    u32 f1330;
    u8 pad1334[0x14];
    u32 f1348;
} UnkStruct_0204e8e8;

extern "C" {
extern char data_02108484[];
extern char data_021084c0[];
extern u8 *gGameData;
extern void *data_027e018c;
u32 strlen(const char *s);
u32 Hash_Lookup2(const char *s, u32 len, u32 poly);
BOOL SaveData_GetBit(void *, u32, void *);
s32 NetManager_GetLinkState(void *);
UnkSess_0204e8e8 *NetManager_GetWfcLink(void *);
BOOL WfcLink_IsRankingReady(UnkSess_0204e8e8 *);
void WfcLink_RequestRankingInit(UnkSess_0204e8e8 *);
void Leaderboards_Process(UnkStruct_0204e8e8 *o);
BOOL Leaderboards_UploadPendingTimes(UnkStruct_0204e8e8 *o);
}

static inline BOOL Has_0204e8e8(u8 i) {
    u8 *q;
    if (i >= 0x18)
        return FALSE;
    q = gGameData + 0x126;
    if (q == 0)
        return FALSE;
    if (SaveData_GetBit(gGameData + 0x174, i, q + 0x48))
        return TRUE;
    return FALSE;
}

BOOL Leaderboards_UploadPendingTimes(UnkStruct_0204e8e8 *o) {
    u8 n;
    u8 i;
    o->f1348 = Hash_Lookup2(data_02108484, strlen(data_02108484), 0x04c11db7);
    n = 0;
    for (i = 0; i < 0x18; i++) {
        if (Has_0204e8e8(i)) {
            n++;
        }
    }
    if (n == 0) {
        return TRUE;
    }
    if (!NetManager_GetLinkState(data_027e018c) || !NetManager_GetWfcLink(data_027e018c) || NetManager_GetWfcLink(data_027e018c)->v3()) {
        o->f1309 = 0;
        o->f1348 = Hash_Lookup2(data_021084c0, strlen(data_021084c0), 0x04c11db7);
        return TRUE;
    }
    if (o->f1330 == 6) {
        o->f1309 = 0;
        return TRUE;
    }
    if (!WfcLink_IsRankingReady(NetManager_GetWfcLink(data_027e018c)) && o->f1330 != 1) {
        o->f1328 = 0;
        o->f1309 = 0;
        o->f1314 = 4;
        o->f1308 = 0;
        WfcLink_RequestRankingInit(NetManager_GetWfcLink(data_027e018c));
        o->f1330 = 1;
    }
    if (o->f1330 == 1) {
        Leaderboards_Process(o);
        return FALSE;
    }
    for (; o->f1308 < 0x18; o->f1308++) {
        if (Has_0204e8e8(o->f1308)) {
            o->f1330 = 3;
            Leaderboards_Process(o);
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
