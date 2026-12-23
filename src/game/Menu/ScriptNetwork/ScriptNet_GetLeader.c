#include <nitro/types.h>
#include <w14/player.h>

#pragma thumb on
void ScriptNet_GetLeader(void *unused, UnkReq_w14 *o)
{
    s32 best = 0;
    u32 i;
    UnkPlayer_w14 *p;
    s32 v;
    if (o->f10 > 0) {
        i = o->fc[0];
        if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i)) {
            p = FrontEnd_GetPlayerData(gFrontEnd, i, 1);
            if (p != 0)
                best = p->fa_hi;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i)) {
                p = FrontEnd_GetPlayerData(gFrontEnd, i, 1);
                if (p != 0) {
                    v = p->fa_hi;
                    if (v > best)
                        best = v;
                }
            }
        }
    }
    ScriptVariant_SetInt(o->f14, best);
}
#pragma thumb reset
