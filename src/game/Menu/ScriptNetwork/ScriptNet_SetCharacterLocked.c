#include <nitro/types.h>
#include <w14/player.h>

#pragma thumb on
void ScriptNet_SetCharacterLocked(void *unused, UnkReq_w14 *o)
{
    u32 idx;
    UnkPlayer_w14 *p;
    if (o->f10 > 1)
        idx = o->fc[1];
    else
        idx = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
    p = FrontEnd_GetPlayerData(gFrontEnd, idx, 1);
    if (p != 0) {
        if (o->fc[0] == 0)
            p->fa_b3 = 0;
        else
            p->fa_b3 = 1;
    }
}
#pragma thumb reset
