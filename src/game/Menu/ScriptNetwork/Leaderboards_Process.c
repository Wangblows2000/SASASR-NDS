#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1300];
    s32 f1300;
    u32 f1304;
    u8 f1308;
    u8 pad1309[0xb];
    s32 f1314;
    u8 f1318[0xc];
    u8 f1324;
    u8 pad1325[7];
    s32 f132c;
    s32 f1330;
    u8 pad1334[4];
    s32 arr[1];
} UnkStruct_0204e510;

typedef struct {
    u8 pad0[0x3c];
    void *f3c;
} UnkMgr_0204e510;

extern u8 *gGameData;
extern UnkMgr_0204e510 *data_027e018c;
s32 DWC_RnkProcess(UnkStruct_0204e510 *);
void SaveData_ClearBit(void *, u8, void *);
void GameData_SetLicenseDataDirty(void *);
void Leaderboards_PutScore(UnkStruct_0204e510 *, u8, s32);
void DWC_RnkResGetOrder(void *);
BOOL RequestLimiter_TryAdd(void *);
void Leaderboards_RequestScores(UnkStruct_0204e510 *, u8, s32, s32, s32);
s32 Leaderboards_ReadResults(UnkStruct_0204e510 *);

#pragma thumb on
void Leaderboards_Process(UnkStruct_0204e510 *o) {
    if (o->f1324 != 0) {
        switch (DWC_RnkProcess(o)) {
        case 0:
            break;
        case 1:
        case 0xf:
            o->f1324 = 0;
            break;
        case 0xe:
            if (o->f1330 == 3 && o->f1308 < 0x18) {
                u8 *g = gGameData;
                u8 *p = g + 0x126;
                if (p != 0) {
                    SaveData_ClearBit(g + 0x174, o->f1308, p + 0x48);
                    GameData_SetLicenseDataDirty(gGameData);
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
            Leaderboards_PutScore(o, o->f1308, o->f1314);
            break;
        case 4:
            DWC_RnkResGetOrder(o->f1318);
            if (RequestLimiter_TryAdd(data_027e018c->f3c)) {
                Leaderboards_RequestScores(o, o->f1308, o->f1314, o->arr[o->f1300], 6);
            }
            break;
        case 5:
            o->f132c = Leaderboards_ReadResults(o);
            o->f1330 = 0;
            { u32 *pm = &o->f1304; s32 *pi = &o->f1300; *pm |= 1 << *pi; (*pi)++; }
            break;
        }
    }
}
#pragma thumb reset
