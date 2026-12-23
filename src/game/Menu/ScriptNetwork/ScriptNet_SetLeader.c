#include <nitro/types.h>
#include "w14/player.h"
#pragma thumb on
void ScriptNet_SetLeader(void *self, UnkReq_w14 *r)
{
    u32 id = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
    u32 v = (u8)r->fc[0] & 3;
    u8 *pl = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, id, 1);
    if (pl != NULL)
        pl[0xa] = (pl[0xa] & ~0xc0) | ((v << 30) >> 24);
    ((u8 *)NetManager_GetSession(data_027e018c))[0x46c] = v;
}
#pragma thumb reset
