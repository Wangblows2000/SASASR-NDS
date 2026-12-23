#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02050e20;

typedef struct {
    u8 pad0[0xc];
} UnkEnt_02050e20;

extern u8 *gGameData;
s32 DWC_GetFriendDataType(UnkEnt_02050e20 *);
void ScriptVariant_SetInt(void *, s32);

#pragma thumb on
void ScriptNet_GetFriendDataType(void *unused, UnkReq_02050e20 *o)
{
    UnkEnt_02050e20 *e = (UnkEnt_02050e20 *)(gGameData + 0x2ac) + o->fc[0];
    if (e != 0) {
        ScriptVariant_SetInt(o->f14, DWC_GetFriendDataType(e));
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}
#pragma thumb reset
