#include <nitro/types.h>
#include <w6/olist.h>

#pragma thumb on

typedef struct {
    void *vt;
    u32 f4;
    void *f8;
    UnkObjList_02020ee8 list;
    u8 pad[0x208 - 0xc - sizeof(UnkObjList_02020ee8)];
    u32 f208;
    u32 f20c;
    u8 f210;
    u8 f211;
    u8 f212;
} UnkStruct_020211dc;

extern void *gRace;
extern u8 *gGameData;
extern void *gDebugMenu;
extern u8 sCrashPenalty[];
extern char data_02105cec[];
extern char data_02105cf8[];
extern char data_02105d00[];
extern char data_02105d0c[];

void *Race_GetLocalRacer(void *);
void DebugMenu_AddFixed(void *, void *, const char *, const char *, s32, s32);
void Racer_SetUnlimitedPickup(void *, u32);
void STAudio_LoadXml(const char *);
void AudioUtil_SNPrintf(char *, s32, const char *, ...);
void GateList_Reset(UnkObjList_02020ee8 *);
void MissionMode_UpdateStars(UnkStruct_020211dc *, s32);

void MissionMode_Init(UnkStruct_020211dc *p) {
    u8 *o;
    p->f8 = Race_GetLocalRacer(gRace);
    p->f211 = 1;
    p->f210 = 0;
    p->f20c = 0;
    p->f208 = 0;
    DebugMenu_AddFixed(gDebugMenu, sCrashPenalty, data_02105cec, data_02105cf8, 1, 0);
    p->f4 = *(u32 *)(gGameData + 0xb20);
    if (gGameData[0xbd4] != 0) {
        Racer_SetUnlimitedPickup(p->f8, *(u32 *)(gGameData + 0xb94));
    }
    STAudio_LoadXml(data_02105d00);
    o = gGameData + 0xacc;
    if (o != NULL) {
        char buf[32];
        AudioUtil_SNPrintf(buf, 0x1f, data_02105d0c, *(u32 *)(o + 0xb8));
        STAudio_LoadXml(buf);
    }
    GateList_Reset(&p->list);
    MissionMode_UpdateStars(p, 0);
}

#pragma thumb reset
