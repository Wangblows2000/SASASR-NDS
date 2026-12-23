#include <nitro/types.h>
#pragma thumb on
typedef struct {
    u8 pad[0x40];
    u32 n;
    u8 pad44[0x14];
    u32 flags[8];
    u32 vals[8];
} UnkSub_0204cf98;
typedef struct {
    u8 pad[0xacc];
    UnkSub_0204cf98 sub;
} UnkG_0204cf98;
typedef struct { u8 pad[0x14]; u8 f14[8]; } UnkMsg_0204cf98;
extern void *gRaceResults;
extern UnkG_0204cf98 *gGameData;
u32 RaceResults_GetStandingCount(void *);
u32 RaceResults_GetStandingCharacter(void *, u32);
void ScriptVariant_SetInt(void *, s32);
void ScriptRace_SetupRacersFromStandings(void *o, UnkMsg_0204cf98 *m) {
    u32 n;
    u32 i;
    n = RaceResults_GetStandingCount(gRaceResults);
    if (n == 0) {
        ScriptVariant_SetInt(m->f14, 0);
        return;
    }
    gGameData->sub.n = n;
    gGameData->sub.flags[0] = 0;
    { UnkSub_0204cf98 *s = &gGameData->sub; s->vals[0] = RaceResults_GetStandingCharacter(gRaceResults, 0); }
    for (i = 1; i < n; i++) {
        gGameData->sub.flags[i] = 1;
        { UnkSub_0204cf98 *s = &gGameData->sub; s->vals[i] = RaceResults_GetStandingCharacter(gRaceResults, i); }
    }
    ScriptVariant_SetInt(m->f14, 1);
}
#pragma thumb reset
