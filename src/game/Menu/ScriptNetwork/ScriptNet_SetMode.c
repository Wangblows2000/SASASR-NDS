#include <nitro/types.h>
#include <w14/player.h>

#pragma thumb on
void ScriptNet_SetMode(void *unused, UnkReq_w14 *o)
{
    UnkPlayer_w14 *p = FrontEnd_GetPlayerData(gFrontEnd, NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c)), 1);
    if (p != 0)
        p->f9_hi = (u8)*o->fc;
}
#pragma thumb reset
