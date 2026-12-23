// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

struct Save_0202b428;
struct Racer_0202b428;
struct Cam_0202b428;

extern "C" {
void *RaceResults_GetCurrent(void *);
u32 ResultList_GetNetPlayer(void *, s32);
void ResultList_SetFinished(void *, u32, u8);
Racer_0202b428 *Race_FindRacerByNetPlayer(void *, s32);
void SaveData_IncrementU16(Save_0202b428 *, u16 *);
void SaveData_UnlockChallenge(Save_0202b428 *, s32);
void SaveData_SetRacerPlayed(Save_0202b428 *, s32);
BOOL SaveData_IsRacerPlayed(Save_0202b428 *, s32);
void SaveData_SetTrackPlayed(Save_0202b428 *, u32);
BOOL SaveData_IsTrackPlayed(Save_0202b428 *, s32);
void CameraManager_ResetCurrent(Cam_0202b428 *);
void Racer_FinishRace(Racer_0202b428 *obj, u8 a1, BOOL a2);
}

struct Save_0202b428 {
    u8 pad0[0xba];
    u16 fba;
    u8 padbc[0xbe - 0xbc];
    u16 fbe;
    u8 padc0[0xc6 - 0xc0];
    u16 fc6;
    u16 fc8;
    u16 fca;
    u16 fcc;

    s32 Total() { return fc6 + fc8 + fca + fcc; }
    void Check() { if (Total() >= 100) SaveData_UnlockChallenge(this, 0x29); }
    void AddA() { SaveData_IncrementU16(this, &fc6); Check(); }
    void AddB() { SaveData_IncrementU16(this, &fc8); Check(); }
    void AddC() { SaveData_IncrementU16(this, &fca); Check(); }
    void AddD() { SaveData_IncrementU16(this, &fcc); Check(); }
    void AddE() { SaveData_IncrementU16(this, &fbe); }
    void AddF() { SaveData_IncrementU16(this, &fba); }
};

struct Racer_0202b428 {
    u8 pad0[0x69c];
    u32 f69c;
    u8 pad6a0[0x834 - 0x6a0];
    s32 f834;
    u8 pad838[4];
    s32 f83c;
    u8 pad840[0x8a4 - 0x840];
    s32 f8a4;
    u8 pad8a8[0x958 - 0x8a8];
    s32 f958;
    u8 pad95c[0x9bc - 0x95c];
    u8 f9bc;
    u8 f9bd;
    u8 f9be;
    u8 f9bf;
    u8 pad9c0[0xa78 - 0x9c0];
    u8 fa78;
    u8 pada79[0xacc - 0xa79];
    u8 facc;
    u8 facd;
    u8 padace[0xb58 - 0xace];
    s32 fb58;
};

struct G64_0202b428 {
    u8 pad0[0x174];
    Save_0202b428 save;
    u8 pad242[0xb08 - 0x174 - sizeof(Save_0202b428)];
    s32 fb08;
    u8 padb0c[0xbd8 - 0xb0c];
    u32 fbd8;
    BOOL IsTA()
    {
        switch (fb08) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 16:
            return FALSE;
        case 12: case 13: case 14: case 15:
            return TRUE;
        }
        return FALSE;
    }
};

struct Ent_0202b428 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[0x28 - 0x20];
};

struct Tab_0202b428 {
    s32 cur;
    s32 count;
    u8 pad8[4];
    Ent_0202b428 *tab;
};

struct Cam_0202b428 {
    u8 pad0[0x24];
    Racer_0202b428 *f24;
};

struct G6c_0202b428 {
    u8 pad0[0x48];
    Cam_0202b428 *f48;
    u8 pad4c[0x778 - 0x4c];
    s32 f778;
};

struct G7c_0202b428 {
    u8 pad0[0x34c];
    u8 f34c;
};

extern "C" {
extern G64_0202b428 *gGameData;
extern G6c_0202b428 *gRace;
extern Tab_0202b428 *gTrackTable;
extern G7c_0202b428 *gRaceResults;
}


#pragma optimization_level 3
#pragma thumb on

void Racer_FinishRace(Racer_0202b428 *obj, u8 a1, BOOL a2)
{
    u32 n;
    u32 v;
    s32 i;
    s32 j;

    if (a2 == 0 && obj->f834 == 2) {
        return;
    }
    n = ResultList_GetNetPlayer(RaceResults_GetCurrent(gRaceResults), 0);
    if (gGameData->IsTA()) {
        Racer_0202b428 *p = Race_FindRacerByNetPlayer(gRace, n);
        if (p != NULL) {
            n = p->f69c;
        } else {
            n = 0;
        }
    }
    if (obj->f69c < n) {
        v = obj->f69c + 1;
    } else if (n == obj->f69c) {
        v = 0;
    } else if (obj->f69c > n) {
        v = obj->f69c;
    }
    ResultList_SetFinished(RaceResults_GetCurrent(gRaceResults), v, a1);
    if (obj->f834 == 0) {
        switch (gGameData->fb08) {
        case 0:
        case 12:
        case 15:
            gGameData->save.AddA();
            break;
        case 1:
            gGameData->save.AddB();
            break;
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            gGameData->save.AddC();
            break;
        case 13:
        case 14:
            gGameData->save.AddD();
            break;
        case 16:
            break;
        }
        if ((gGameData->fb08 == 0 || gGameData->fb08 == 12) && obj->fb58 == 1 && obj->f83c == 1) {
            if (gTrackTable->tab[gTrackTable->cur].f18 == 4 && gTrackTable->tab[gTrackTable->cur].f1c == 0 && obj->f8a4 >= 4) {
                SaveData_UnlockChallenge(&gGameData->save, 0x2b);
            }
        }
        if (obj->fb58 == 1) {
            if (gGameData->fb08 == 12 || gGameData->fb08 == 14 || gGameData->fb08 == 13) {
                if (gRaceResults->f34c != 0) {
                    SaveData_UnlockChallenge(&gGameData->save, 0x13);
                }
                gGameData->save.AddE();
            }
        }
        if (obj->fb58 == 1 && obj->f9bf != 0) {
            if (gGameData->fb08 == 0 || gGameData->fb08 == 12 || gGameData->fb08 == 2) {
                SaveData_UnlockChallenge(&gGameData->save, 0x27);
            }
        }
        if (obj->fb58 == 1 && gRace->f778 == 0) {
            gGameData->save.AddF();
            if (obj->f9be != 0) {
                SaveData_UnlockChallenge(&gGameData->save, 0x26);
            }
            if (obj->f958 > 0) {
                SaveData_UnlockChallenge(&gGameData->save, 0x25);
            }
            if (obj->fa78 != 0) {
                SaveData_UnlockChallenge(&gGameData->save, 0x24);
            }
        }
        if ((u32)gRace->f778 <= 1) {
            if (obj->f9bc == 0) {
                SaveData_UnlockChallenge(&gGameData->save, 0x28);
            }
            if (obj->f83c == 14) {
                if (gTrackTable->tab[gTrackTable->cur].f18 == 2 && gTrackTable->tab[gTrackTable->cur].f1c == 1 && obj->f9bd == 0) {
                    SaveData_UnlockChallenge(&gGameData->save, 0x2d);
                }
            }
        }
        if (gRace->f778 == 15 || gRace->f778 == 12 || (u32)gRace->f778 <= 1) {
            SaveData_SetRacerPlayed(&gGameData->save, obj->f83c);
            for (i = 0; i < 20; i++) {
                if (!SaveData_IsRacerPlayed(&gGameData->save, i)) {
                    break;
                }
            }
            for (j = 0; j < 20; j++) {
                SaveData_IsRacerPlayed(&gGameData->save, j);
            }
            if (i == 20) {
                SaveData_UnlockChallenge(&gGameData->save, 0x18);
            }
        }
        if ((u32)gRace->f778 <= 1) {
            SaveData_SetTrackPlayed(&gGameData->save, gGameData->fbd8);
            for (i = 0; i < gTrackTable->count; i++) {
                if (!SaveData_IsTrackPlayed(&gGameData->save, i)) {
                    break;
                }
            }
            if (i == 24) {
                SaveData_UnlockChallenge(&gGameData->save, 0x19);
            }
        }
    }
    {
        Cam_0202b428 *p = gRace->f48;
        if (p->f24 == obj) {
            CameraManager_ResetCurrent(p);
        }
    }
    obj->facc = 1;
    obj->facd = a1;
}
#pragma thumb reset
