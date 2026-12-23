#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    u32 *args;
    u8 pad10[4];
    u8 ret[8];
} UnkReq_0204d834;

extern void *gMissionResult;
s32 MissionResult_GetMissionId(void *);
s32 MissionResult_GetCharacter(void *);
s32 MissionResult_GetDistance(void *);
s32 MissionResult_GetStars(void *);
s32 MissionResult_WasQuit(void *);
BOOL MissionResult_HasFailed(void *);
void ScriptVariant_SetInt(void *, s32);
void ScriptVariant_SetUlong(void *, s32);

#pragma thumb on
void ScriptRace_GetMissionResult(void *self, UnkReq_0204d834 *req) {
    switch (req->args[0]) {
    case 0x49225ffd:
        ScriptVariant_SetInt(req->ret, MissionResult_GetMissionId(gMissionResult));
        break;
    case 0x18da9315:
        ScriptVariant_SetInt(req->ret, MissionResult_GetDistance(gMissionResult));
        break;
    case 0x8d20a970:
        ScriptVariant_SetInt(req->ret, MissionResult_GetStars(gMissionResult));
        break;
    case 0xecafa01f:
        ScriptVariant_SetInt(req->ret, MissionResult_GetCharacter(gMissionResult));
        break;
    case 0x668ad35e:
        if (MissionResult_HasFailed(gMissionResult)) {
            ScriptVariant_SetInt(req->ret, 0);
        } else {
            ScriptVariant_SetInt(req->ret, 1);
        }
        break;
    case 0x132c557f:
        ScriptVariant_SetUlong(req->ret, 0x14);
        break;
    case 0xfd270921:
        ScriptVariant_SetInt(req->ret, MissionResult_WasQuit(gMissionResult));
        break;
    }
}
#pragma thumb reset
