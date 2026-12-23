#include <nitro/types.h>

extern void *data_027e018c;
void *NetManager_GetSession(void *);
u32 NetSession_GetLocalPlayer(void *);
BOOL NetSession_IsPlayerActive(void *, u32);
void ScriptVariant_SetUlong(void *, u32);

#pragma thumb on
void ScriptNet_GetPlayerCount(void *unused, u8 *o)
{
    u32 n = 0;
    u32 i;
    if (NetManager_GetSession(data_027e018c) != 0) {
        for (i = 0; i < 4; i++) {
            if (i == NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c)) ||
                NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i))
                n++;
        }
    }
    ScriptVariant_SetUlong(o + 0x14, n);
}
#pragma thumb reset
