#include <nitro/types.h>
#include <w14/player.h>

s32 NetManager_GetLinkType(void *);

#pragma thumb on
void ScriptNet_SetLocalPlayerReady(void *unused, UnkReq_w14 *o)
{
    if (NetManager_GetLinkType(data_027e018c) == 1 || NetManager_GetLinkType(data_027e018c) == 2 ||
        NetManager_GetLinkType(data_027e018c) == 3) {
        UnkPlayer_w14 *p = FrontEnd_GetPlayerData(gFrontEnd, NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c)), 1);
        if (o->fc[0] != 0)
            p->fa_b0 = 1;
        else
            p->fa_b0 = 0;
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}
#pragma thumb reset
