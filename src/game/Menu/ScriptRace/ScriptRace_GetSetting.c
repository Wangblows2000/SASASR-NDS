#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    u32 *args;
    s32 nargs;
    u8 ret[8];
} UnkReq_0204cdc0;

typedef struct {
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
} UnkG_0204cdc0;

extern UnkG_0204cdc0 *gGameData;
extern UnkG_0204cdc0 *gRacers[];
void ScriptVariant_SetInt(void *, s32);
void ScriptVariant_SetUlong(void *, s32);

#pragma thumb on
void ScriptRace_GetSetting(void *self, UnkReq_0204cdc0 *req) {
    switch (req->args[0]) {
    case 0x0b2783c6:
        ScriptVariant_SetInt(req->ret, gGameData->fb0c);
        break;
    case 0x84dd774d:
        ScriptVariant_SetInt(req->ret, gGameData->fb10);
        break;
    case 0x33c79630:
        ScriptVariant_SetInt(req->ret, gGameData->fb08);
        break;
    case 0x51bd047c:
        if (req->nargs == 2) {
            ScriptVariant_SetInt(req->ret, gGameData->fb44[req->args[1]]);
        } else {
            ScriptVariant_SetInt(req->ret, gGameData->fb44[0]);
        }
        break;
    case 0xf87283ba: {
        UnkG_0204cdc0 *p;
        if (req->nargs == 2) {
            p = gRacers[req->args[1]];
        } else {
            p = gRacers[0];
        }
        if (p != 0) {
            ScriptVariant_SetInt(req->ret, p->fb58);
        }
        break;
    }
    case 0xe095fdd9:
        ScriptVariant_SetUlong(req->ret, gGameData->fae4);
        break;
    case 0x718d6b7b:
        ScriptVariant_SetInt(req->ret, gGameData->fb8c);
        break;
    case 0x9318dd41:
        ScriptVariant_SetInt(req->ret, gGameData->fb18);
        break;
    case 0x4ecf88cf:
        ScriptVariant_SetInt(req->ret, gGameData->fb1c);
        break;
    case 0x28c185dc:
        ScriptVariant_SetInt(req->ret, gGameData->fb98);
        break;
    case 0x2ab90129:
        ScriptVariant_SetInt(req->ret, gGameData->fbd0);
        break;
    case 0x7c34e3dc:
        ScriptVariant_SetInt(req->ret, gGameData->fb14);
        break;
    }
}
#pragma thumb reset
