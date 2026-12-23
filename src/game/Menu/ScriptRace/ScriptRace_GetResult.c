#include <nitro/types.h>

typedef struct UnkReq_0204d38c_s {
    u8 pad0[0xc];
    u32 *args;
    s32 mode;
    u8 ret[8];
} UnkReq_0204d38c;

extern void *gRaceResults;
extern u8 *gGameData;
void *RaceResults_GetCurrent(void *);
s32 ResultList_GetName(void *, u32);
s32 ResultList_GetCharacter(void *, u32);
s32 ResultList_GetWins(void *, u32);
s32 ResultList_GetRank(void *, u32);
s32 ResultList_GetPoints(void *, u32);
s32 ResultList_GetTime(void *, u32);
s32 ResultList_IsFinished(void *, u32);
s32 ResultList_GetCount(void *);
s32 RaceResults_GetStandingRank(void *, u32);
s32 RaceResults_GetStandingChange(void *, u32);
s32 RaceResults_GetStandingWinRank(void *, u32);
s32 RaceResults_GetStandingPoints(void *, u32);
s32 RaceResults_GetRaceIndex(void *);
s32 RaceResults_GetCup(void *);
u32 RaceResults_GetDistance(void *);
s32 RaceResults_GetRivalsBeaten(void *);
s32 RaceResults_GetCupBonus(void *);
void ScriptVariant_SetConstString(void *, s32);
void ScriptVariant_SetInt(void *, s32);
void ScriptVariant_SetUlong(void *, s32);

#pragma thumb on
void ScriptRace_GetResult(void *self, UnkReq_0204d38c *req) {
    switch (req->args[0]) {
    case 0x8e5d4281:
        if (req->mode == 1) {
            ScriptVariant_SetConstString(req->ret, ResultList_GetName(RaceResults_GetCurrent(gRaceResults), 0));
        } else {
            ScriptVariant_SetConstString(req->ret, ResultList_GetName(RaceResults_GetCurrent(gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x8aa90522:
        if (req->mode == 1) {
            ScriptVariant_SetInt(req->ret, ResultList_GetCharacter(RaceResults_GetCurrent(gRaceResults), 0));
        } else {
            ScriptVariant_SetInt(req->ret, ResultList_GetCharacter(RaceResults_GetCurrent(gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xc49ee20a:
        if (req->mode == 1) {
            ScriptVariant_SetUlong(req->ret, ResultList_GetWins(RaceResults_GetCurrent(gRaceResults), 0));
        } else {
            ScriptVariant_SetUlong(req->ret, ResultList_GetWins(RaceResults_GetCurrent(gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x93c8d9dc:
        if (req->mode == 1) {
            ScriptVariant_SetUlong(req->ret, ResultList_GetRank(RaceResults_GetCurrent(gRaceResults), 0));
        } else {
            ScriptVariant_SetUlong(req->ret, ResultList_GetRank(RaceResults_GetCurrent(gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x26ed1e6a:
        if (req->mode == 1) {
            ScriptVariant_SetUlong(req->ret, RaceResults_GetStandingRank(gRaceResults, 0));
        } else {
            ScriptVariant_SetUlong(req->ret, RaceResults_GetStandingRank(gRaceResults, (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x323e5b64:
        if (req->mode == 1) {
            ScriptVariant_SetInt(req->ret, RaceResults_GetStandingChange(gRaceResults, 0));
        } else {
            ScriptVariant_SetInt(req->ret, RaceResults_GetStandingChange(gRaceResults, (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x561ffa61:
        if (req->mode == 1) {
            ScriptVariant_SetUlong(req->ret, RaceResults_GetStandingWinRank(gRaceResults, 0));
        } else {
            ScriptVariant_SetUlong(req->ret, RaceResults_GetStandingWinRank(gRaceResults, (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xcf0756f6:
        if (req->mode == 1) {
            ScriptVariant_SetUlong(req->ret, ResultList_GetPoints(RaceResults_GetCurrent(gRaceResults), 0));
        } else {
            ScriptVariant_SetUlong(req->ret, ResultList_GetPoints(RaceResults_GetCurrent(gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xb71a94a8:
        if (req->mode == 1) {
            ScriptVariant_SetUlong(req->ret, RaceResults_GetStandingPoints(gRaceResults, 0));
        } else {
            ScriptVariant_SetUlong(req->ret, RaceResults_GetStandingPoints(gRaceResults, (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xdd31df67:
        ScriptVariant_SetUlong(req->ret, ResultList_GetCount(RaceResults_GetCurrent(gRaceResults)));
        break;
    case 0x9c07b10a:
        ScriptVariant_SetUlong(req->ret, RaceResults_GetRaceIndex(gRaceResults));
        break;
    case 0xf00266cb:
        ScriptVariant_SetUlong(req->ret, RaceResults_GetCup(gRaceResults));
        break;
    case 0xaf27f4e7:
        ScriptVariant_SetInt(req->ret, *(s32 *)((u8 *)gRaceResults + 0x334));
        break;
    case 0x90c07478:
        if (req->mode == 1) {
            ScriptVariant_SetUlong(req->ret, ResultList_GetTime(RaceResults_GetCurrent(gRaceResults), 0));
        } else {
            ScriptVariant_SetUlong(req->ret, ResultList_GetTime(RaceResults_GetCurrent(gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xef486420:
        ScriptVariant_SetUlong(req->ret, RaceResults_GetDistance(gRaceResults) / 10);
        break;
    case 0x624e164f:
        ScriptVariant_SetUlong(req->ret, RaceResults_GetRivalsBeaten(gRaceResults));
        break;
    case 0x65a37152:
        ScriptVariant_SetUlong(req->ret, RaceResults_GetCupBonus(gRaceResults));
        break;
    case 0xd90810f4:
        ScriptVariant_SetUlong(req->ret, *(s32 *)((u8 *)gRaceResults + 0x338));
        break;
    case 0x5016dac6:
        if (req->mode == 1) {
            ScriptVariant_SetInt(req->ret, ResultList_IsFinished(RaceResults_GetCurrent(gRaceResults), 0));
        } else {
            ScriptVariant_SetInt(req->ret, ResultList_IsFinished(RaceResults_GetCurrent(gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xda79e95a:
        ScriptVariant_SetInt(req->ret, gGameData[0xbd1]);
        break;
    }
}
#pragma thumb reset
