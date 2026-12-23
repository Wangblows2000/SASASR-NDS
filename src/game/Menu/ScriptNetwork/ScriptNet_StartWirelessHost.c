#include <nitro/types.h>

extern void *data_027e018c;
extern u8 *gFrontEnd;
BOOL NetManager_GetLinkType(void *);
void *NetManager_GetSession(void *);
void NetSession_Reset(void *);
BOOL NetManager_StartHostLink(void *, s32, s32);
u8 *NetManager_GetHostLink(void *);
void ScriptVariant_SetInt(void *, s32);

#pragma thumb on
void ScriptNet_StartWirelessHost(void *unused, u8 *o)
{
    if (NetManager_GetLinkType(data_027e018c) == 0) {
        NetSession_Reset(NetManager_GetSession(data_027e018c));
        if (NetManager_StartHostLink(data_027e018c, 1, 4)) {
            NetManager_GetHostLink(data_027e018c)[0x31d7] = 0;
            gFrontEnd[0x78c] = 1;
            ScriptVariant_SetInt(o + 0x14, 1);
            return;
        }
    }
    ScriptVariant_SetInt(o + 0x14, 0);
}
#pragma thumb reset
