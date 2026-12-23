#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02050d90;

extern void *data_027e018c;
s32 NetManager_GetLinkType(void *);
void *NetManager_GetWfcLink(void *);
s32 WfcLink_GetFriendPlayerCount(void *, s32, u8 *);
void ScriptVariant_SetInt(void *, s32);

#pragma thumb on
void ScriptNet_GetFriendMaxPlayers(void *unused, UnkReq_02050d90 *o)
{
    u8 v;
    if (NetManager_GetLinkType(data_027e018c) == 3 && NetManager_GetWfcLink(data_027e018c) != 0) {
        WfcLink_GetFriendPlayerCount(NetManager_GetWfcLink(data_027e018c), o->fc[0], &v);
        ScriptVariant_SetInt(o->f14, v);
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}
#pragma thumb reset
