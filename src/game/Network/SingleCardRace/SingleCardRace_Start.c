#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x3c];
    s32 f3c;
    s32 f40;
    s32 f44;
    u8 pad48[0x58 - 0x48];
    s32 f58;
    s32 f5c;
    u8 pad60[0x78 - 0x60];
    s32 f78;
    s32 f7c;
    u8 pad80[0x98 - 0x80];
    s32 f98;
    s32 f9c;
    u8 pada0[0xbc - 0xa0];
    s32 fbc;
    s32 fc0;
    u8 padc4[0x101 - 0xc4];
    u8 f101;
    u8 f102;
    u8 f103;
    u8 f104;
} UnkStruct_020186a8;

extern u8 *gGameData;
extern void *data_027e018c;
extern void *gRaceResults;
void GameData_ResetRaceSetup(u8 *);
void *NetManager_GetSession(void *);
s32 NetSession_GetLocalPlayer(void *);
void RaceResults_Reset(void *);
void MainLoop_SetNextState(s32);

static inline BOOL check_mode2(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void SingleCardRace_Start(s32 a, s32 b, s32 c, s32 d) {
    UnkStruct_020186a8 *p;
    GameData_ResetRaceSetup(gGameData);
    p = (UnkStruct_020186a8 *)(gGameData + 0xacc);
    p->f3c = 15;
    p->f40 = 2;
    p->f44 = 3;
    p->fbc = a;
    p->fc0 = b;
    p->f101 = 1;
    p->f103 = 0;
    p->f104 = 1;
    p->f78 = c;
    p->f7c = d;
    if (!check_mode2()) {
        p->f58 = 0;
        p->f5c = 2;
        p->f98 = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
        p->f9c = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c)) == 0;
    } else {
        p->f58 = 2;
        p->f5c = 0;
        p->f98 = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c)) == 0;
        p->f9c = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
    }
    RaceResults_Reset(gRaceResults);
    MainLoop_SetNextState(3);
}

#pragma thumb reset
