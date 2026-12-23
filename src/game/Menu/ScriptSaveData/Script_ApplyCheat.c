#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[8];
    u8 *types;
    u32 *vals;
} UnkReq_020528ac;

typedef struct {
    u8 d[0x18];
} UnkEnt_020528ac;

extern u8 *gGameData;
extern s32 gDebugForcedPickup;
void GameData_UnlockEverything(u8 *g);
void GameData_UnlockAllMusic(u8 *g);
void GameData_UnlockAllTracks(u8 *g);
void GameData_UnlockAllRacers(u8 *g);
void GameData_UnlockAllMissions(u8 *g);
void GameData_UnlockAllCups(u8 *g);
void GameData_SetCheatSegaMiles(u8 *g);
void GameData_UnlockAllChallenges(u8 *g);
void License_AddSegaMiles(UnkEnt_020528ac *e, u32 v);
void License_AddRacePoints(UnkEnt_020528ac *e, u32 v);

static inline UnkEnt_020528ac *Ent_020528ac(void) {
    return (UnkEnt_020528ac *)(gGameData + 0x10) + gGameData[0x1484];
}

static inline void Give_020528ac(u32 v) {
    License_AddSegaMiles(Ent_020528ac(), v);
    License_AddRacePoints(Ent_020528ac(), v);
}

void Script_ApplyCheat(void *unused, UnkReq_020528ac *req) {
    switch (req->vals[0]) {
    case 0:
        GameData_UnlockEverything(gGameData);
        break;
    case 1:
        GameData_UnlockAllMusic(gGameData);
        break;
    case 2:
        GameData_UnlockAllTracks(gGameData);
        break;
    case 3:
        GameData_UnlockAllRacers(gGameData);
        break;
    case 4:
        GameData_UnlockAllMissions(gGameData);
        break;
    case 5:
        GameData_UnlockAllCups(gGameData);
        break;
    case 6:
        GameData_SetCheatSegaMiles(gGameData);
        break;
    case 7:
        GameData_UnlockAllChallenges(gGameData);
        break;
    case 8:
        gDebugForcedPickup = 0x12;
        break;
    case 9:
        Give_020528ac(0x3a980);
        break;
    case 10:
        Give_020528ac(0x77a10);
        break;
    case 11:
        Give_020528ac(0xf1b30);
        break;
    case 12:
        Give_020528ac(0x1e5d70);
        break;
    case 13:
        Give_020528ac(0x3ce1f0);
        break;
    case 14:
        Give_020528ac(0x79eaf0);
        break;
    }
}

#pragma thumb reset
