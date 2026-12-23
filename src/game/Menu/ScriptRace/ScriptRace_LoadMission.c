#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18; } UnkStruct_0204d920;
extern void *gFrontEndParams;
UnkStruct_0204d920 *FrontEndParams_GetMissionFile(void *);
void RaceSetup_LoadMission(UnkStruct_0204d920 *);
void ScriptRace_LoadMission(void) {
    UnkStruct_0204d920 t;
    UnkStruct_0204d920 *p = FrontEndParams_GetMissionFile(gFrontEndParams);
    t.f0 = p->f0;
    t.f4 = p->f4;
    t.f8 = p->f8;
    t.fc = p->fc;
    t.f10 = p->f10;
    t.f14 = p->f14;
    t.f18 = p->f18;
    RaceSetup_LoadMission(&t);
}
#pragma thumb reset
