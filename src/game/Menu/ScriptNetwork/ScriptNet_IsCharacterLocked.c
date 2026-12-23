#include <nitro/types.h>
#include <w14/player.h>

#pragma thumb on
void ScriptNet_IsCharacterLocked(void *unused, UnkReq_w14 *o)
{
    u32 idx;
    UnkPlayer_w14 *p;
    if (o->f10 > 0)
        idx = *o->fc;
    else
        idx = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
    p = FrontEnd_GetPlayerData(gFrontEnd, idx, 1);
    if (p != 0)
        ScriptVariant_SetInt(o->f14, p->fa_b3);
}
#pragma thumb reset
