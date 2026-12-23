#include <nitro/types.h>
#include "game/Menu/ScriptRace.h"
#include "engine/Script/ScriptVm.h"
#include "game/Race/GameMode.h"
#include "game/Results/RaceResults.h"
#include "game/Save/GameData.h"

typedef struct UnkG_0204cdc0 UnkG_0204cdc0;
typedef struct UnkG_0204cf98 UnkG_0204cf98;
typedef struct UnkSub_0204cf98 UnkSub_0204cf98;

struct UnkG_0204cdc0 {
    u8 pad0[0xae4];
    u8 fae4;
    u8 padae5[0xb08 - 0xae5];
    s32 fb08;
    s32 fb0c;
    s32 fb10;
    s32 fb14;
    s32 fb18;
    s32 fb1c;
    u8 padb20[0xb44 - 0xb20];
    s32 fb44[5];
    s32 fb58;
    u8 padb5c[0xb8c - 0xb5c];
    s32 fb8c;
    u8 padb90[0xb98 - 0xb90];
    s32 fb98;
    u8 padb9c[0xbd0 - 0xb9c];
    u8 fbd0;
};

struct UnkSub_0204cf98 {
    u8 pad[0x40];
    u32 n;
    u8 pad44[0x14];
    u32 flags[8];
    u32 vals[8];
};

struct UnkG_0204cf98 {
    u8 pad[0xacc];
    UnkSub_0204cf98 sub;
};

#define W56_S32(o) (*(s32 *)((*(u8 * *)&gGameData) + (o)))
#define W56_U8(o) (*(u8 *)((*(u8 * *)&gGameData) + (o)))

#pragma thumb on
void ScriptRace_SetSetting(void *self, UnkReq_0204cc40 *req) {
    UnkArgs_0204cc40 *a = req->args;
    switch (a->key) {
    case 0x33c79630:
        if (a->val <= 0x11) {
            W56_S32(0xb08) = a->val;
        }
        break;
    case 0x3889e78d:
        if (a->val < 0xb) {
            W56_S32(0xb88) = a->val;
        }
        break;
    case 0x718d6b7b:
        if (a->val <= 3) {
            W56_S32(0xb8c) = a->val;
        }
        break;
    case 0x84dd774d:
        W56_S32(0xb10) = a->val;
        break;
    case 0x0b2783c6:
        W56_S32(0xb0c) = a->val;
        break;
    case 0x1d662126:
        W56_U8(0xbcd) = a->val != 0;
        break;
    case 0xc196bd30:
        W56_U8(0xbcf) = a->val != 0;
        break;
    case 0xe095fdd9:
        W56_U8(0xae4) = a->val;
        break;
    case 0x28c185dc:
        W56_S32(0xb98) = a->val;
        break;
    case 0x2ab90129:
        W56_U8(0xbd0) = a->val != 0;
        break;
    case 0x4ecf88cf:
        W56_S32(0xb1c) = a->val;
        break;
    case 0x9318dd41:
        W56_S32(0xb18) = a->val;
        break;
    case 0x7c34e3dc:
        W56_S32(0xb14) = a->val;
        break;
    }
}

void ScriptRace_GetSetting(void *self, UnkReq_0204cdc0 *req) {
    switch (req->args[0]) {
    case 0x0b2783c6:
        ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fb0c);
        break;
    case 0x84dd774d:
        ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fb10);
        break;
    case 0x33c79630:
        ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fb08);
        break;
    case 0x51bd047c:
        if (req->nargs == 2) {
            ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fb44[req->args[1]]);
        } else {
            ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fb44[0]);
        }
        break;
    case 0xf87283ba: {
        UnkG_0204cdc0 *p;
        if (req->nargs == 2) {
            p = (UnkG_0204cdc0 *)gRacers[req->args[1]];
        } else {
            p = (UnkG_0204cdc0 *)gRacers[0];
        }
        if (p != 0) {
            ScriptVariant_SetInt(req->ret, p->fb58);
        }
        break;
    }
    case 0xe095fdd9:
        ScriptVariant_SetUlong(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fae4);
        break;
    case 0x718d6b7b:
        ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fb8c);
        break;
    case 0x9318dd41:
        ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fb18);
        break;
    case 0x4ecf88cf:
        ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fb1c);
        break;
    case 0x28c185dc:
        ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fb98);
        break;
    case 0x2ab90129:
        ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fbd0);
        break;
    case 0x7c34e3dc:
        ScriptVariant_SetInt(req->ret, (*(UnkG_0204cdc0 * *)&gGameData)->fb14);
        break;
    }
}

void ScriptRace_ResetSetup(void) {
    GameData_ResetRaceSetup((UnkStruct_02015f1c *)*(u32 *)((u8 *)&gGameData));
}

void ScriptRace_SetupRacersFromStandings(void *o, UnkMsg_0204cf98 *m) {
    u32 n;
    u32 i;
    n = RaceResults_GetStandingCount((s32)gRaceResults);
    if (n == 0) {
        ScriptVariant_SetInt(m->f14, 0);
        return;
    }
    (*(UnkG_0204cf98 * *)&gGameData)->sub.n = n;
    (*(UnkG_0204cf98 * *)&gGameData)->sub.flags[0] = 0;
    { UnkSub_0204cf98 *s = &(*(UnkG_0204cf98 * *)&gGameData)->sub; s->vals[0] = RaceResults_GetStandingCharacter((s32)gRaceResults, 0); }
    for (i = 1; i < n; i++) {
        (*(UnkG_0204cf98 * *)&gGameData)->sub.flags[i] = 1;
        { UnkSub_0204cf98 *s = &(*(UnkG_0204cf98 * *)&gGameData)->sub; s->vals[i] = RaceResults_GetStandingCharacter((s32)gRaceResults, i); }
    }
    ScriptVariant_SetInt(m->f14, 1);
}
#pragma thumb reset

