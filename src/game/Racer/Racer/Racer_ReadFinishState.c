// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 a, b, c, d, e;
    s32 f, g;
    s32 arr[12];
} UnkCfg_0202ce48;

struct UnkStruct_0202ce48 {
    u8 pad0[0x69c];
    s32 f69c;
    u8 pad6a0[0x7b4 - 0x6a0];
    u8 t7b4[0x834 - 0x7b4];
    s32 f834;
    u8 pad838[0xaa0 - 0x838];
    s32 faa0;
    u8 padaa4[4];
    s32 faa8;
    u8 padaac[0xab8 - 0xaac];
    s32 fab8;
    s32 fabc;
    s32 fac0;
    u8 padac4[0xacd - 0xac4];
    u8 facd;
    u8 face;
};

struct UnkVObj_0202ce48 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(UnkStruct_0202ce48 *, UnkCfg_0202ce48 *);
};

struct UnkMgr_0202ce48 {
    u8 pad0[0x60];
    UnkVObj_0202ce48 *f60;
};

extern "C" {

extern UnkMgr_0202ce48 *gRace;
extern void *gRaceResults;

void RacerCounters_Set(void *, s32, s32, s32);
void *RaceResults_GetCurrent(void *);
void ResultList_IsFinished(void *, s32);
void Racer_FinishRace(UnkStruct_0202ce48 *, s32, s32);

void Racer_ReadFinishState(UnkStruct_0202ce48 *o, UnkCfg_0202ce48 *c)
{
    s32 i;
    if (o->f834 == 2) {
        gRace->f60->v26(o, c);
        o->faa8 = c->a;
        o->faa0 = c->b;
        o->fab8 = c->c;
        o->fabc = c->d;
        o->fac0 = c->e;
        o->face = c->f != 0 ? 1 : 0;
        o->facd = c->g != 0 ? 1 : 0;
        for (i = 0; i < 12; i++) {
            RacerCounters_Set(o->t7b4, i, c->arr[i], 1);
        }
        ResultList_IsFinished(RaceResults_GetCurrent(gRaceResults), o->f69c);
        Racer_FinishRace(o, o->facd, 1);
    }
}

}

#pragma thumb reset
