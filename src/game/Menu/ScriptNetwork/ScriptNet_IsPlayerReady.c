#include <nitro/types.h>
#include <w14/player.h>

s32 NetManager_GetLinkType(void *);

#pragma thumb on
void ScriptNet_IsPlayerReady(void *unused, UnkReq_w14 *o)
{
    if (NetManager_GetLinkType(data_027e018c) == 1 || NetManager_GetLinkType(data_027e018c) == 2 ||
        NetManager_GetLinkType(data_027e018c) == 3) {
        ScriptVariant_SetInt(o->f14, FrontEnd_GetPlayerData(gFrontEnd, o->fc[0], 1)->fa_b0);
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}
#pragma thumb reset
