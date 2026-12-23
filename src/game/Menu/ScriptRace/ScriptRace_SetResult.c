#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; } UnkArgs_0204d79c;
typedef struct { u8 pad[0xc]; UnkArgs_0204d79c *fc; } UnkMsg_0204d79c;
typedef struct { u8 pad[0x334]; u32 f334; u32 f338; } UnkObj_0204d79c;
extern UnkObj_0204d79c *gRaceResults;
void *RaceResults_GetCurrent(void *);
void ResultList_SetPoints(void *, u32, u32);
void RaceResults_Reset(void *);
void RaceResults_NextRace(void *);
void RaceResults_SetCup(void *, u32);
void ScriptRace_SetResult(void *o, UnkMsg_0204d79c *m) {
    UnkArgs_0204d79c *a = m->fc;
    switch (a->f0) {
    case 0xcf0756f6:
        ResultList_SetPoints(RaceResults_GetCurrent(gRaceResults), a->f4, a->f8);
        break;
    case 0xf7d08bd9:
        RaceResults_Reset(gRaceResults);
        break;
    case 0x37e32d60:
        RaceResults_NextRace(gRaceResults);
        break;
    case 0xf00266cb:
        RaceResults_SetCup(gRaceResults, a->f4);
        break;
    case 0xd90810f4:
        gRaceResults->f338 = a->f4;
        break;
    case 0xaf27f4e7:
        gRaceResults->f334 = a->f4;
        break;
    }
}
#pragma thumb reset
