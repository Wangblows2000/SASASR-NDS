#include <nitro/types.h>
#include <w14/player.h>

#pragma thumb on
void ScriptNet_GetRandomSeed(void *unused, UnkReq_w14 *o)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i)) {
            UnkPlayer_w14 *p = FrontEnd_GetPlayerData(gFrontEnd, i, 1);
            u8 b = p->f5;
            if (b & 0x80) {
                UnkVal_w14 v;
                v.val = (u8)(b & 0x7f);
                v.type = 2;
                ScriptVariant_Assign(o->f14, &v);
                ScriptVariant_dtor(&v);
                return;
            }
        }
    }
}
#pragma thumb reset
