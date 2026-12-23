#include <nitro/types.h>

extern void *data_027e018c;
s32 NetManager_GetLinkType(void *);
void *NetManager_GetWfcLink(void *);
void *NetManager_GetHostLink(void *);
s32 WfcLink_IsMatchSuspended(void *);
s32 WirelessHostLink_IsEntryClosed(void *);
void ScriptVariant_SetInt(void *, s32);

#pragma thumb on
void ScriptNet_IsEntryClosed(void *unused, u8 *o)
{
    switch (NetManager_GetLinkType(data_027e018c)) {
    case 3:
        ScriptVariant_SetInt(o + 0x14, WfcLink_IsMatchSuspended(NetManager_GetWfcLink(data_027e018c)));
        break;
    case 1:
        ScriptVariant_SetInt(o + 0x14, WirelessHostLink_IsEntryClosed(NetManager_GetHostLink(data_027e018c)));
        break;
    }
}
#pragma thumb reset
