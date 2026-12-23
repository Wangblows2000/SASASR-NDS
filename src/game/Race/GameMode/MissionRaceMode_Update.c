// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0202173c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    u8 *f4;
    u8 *f8;
};

extern "C" {

extern u8 *gRace;
extern u8 *gRacers[];

void Race_CountStillRacing(u8 *);
void Race_SetTimer(u8 *, s32, s32);
void MissionMode_StoreResult(UnkObj_0202173c *);
void Race_SetState(u8 *, s32);
void Hud_HideOverlays(void *);
void MissionEndMessages_PlayResult(void *, u8 *, s32);
void MissionEndMessages_ShowPlace(void *, s32);
void MissionMode_SetFailed(UnkObj_0202173c *);
void MissionMode_ShowTimeOutMessage(UnkObj_0202173c *);

void MissionRaceMode_Update(UnkObj_0202173c *o)
{
    s32 i;
    u8 *g;
    s32 n;

    Race_CountStillRacing(gRace);
    g = gRace;
    n = *(s32 *)(g + 0x774);
    for (i = 0; i < n; i++) {
        if (gRacers[i][0xacc] != 0) {
            if (g[0x785] == 0 && o->f8[0xacc] == 0) {
                Race_SetTimer(g, 0x708, 0);
            }
            gRace[0x785] = 1;
            break;
        }
    }
    if (o->f8[0xacc] != 0) {
        o->v31();
        MissionMode_StoreResult(o);
        Race_SetState(gRace, 3);
        Hud_HideOverlays(*(void **)(gRace + 0x4c));
    }
    o->v30();
    if (o->f8[0xacc] != 0) {
        if (o->f8[0xace] == 0) {
            MissionEndMessages_PlayResult(*(void **)(gRace + 0x5c), o->f8, 1);
            MissionEndMessages_ShowPlace(*(void **)(gRace + 0x5c), *(s32 *)(o->f8 + 0xb58));
        } else {
            MissionEndMessages_PlayResult(*(void **)(gRace + 0x5c), o->f8, 0);
            MissionMode_SetFailed(o);
            MissionMode_ShowTimeOutMessage(o);
        }
    }
}

}

#pragma thumb reset
