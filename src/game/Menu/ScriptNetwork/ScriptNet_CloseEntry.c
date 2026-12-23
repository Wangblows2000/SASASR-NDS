#include <nitro/types.h>

extern void *data_027e018c;
s32 NetManager_GetLinkType(void *);
void *NetManager_GetWfcLink(void *);
void *NetManager_GetHostLink(void *);
void WirelessHostLink_RequestCloseEntry(void *);
void WirelessHostLink_RequestUpdateGameInfo(void *);
void WfcLink_RequestSuspendMatch(void *);

#pragma thumb on
void ScriptNet_CloseEntry(void)
{
    if (NetManager_GetLinkType(data_027e018c) == 1) {
        WirelessHostLink_RequestCloseEntry(NetManager_GetHostLink(data_027e018c));
        WirelessHostLink_RequestUpdateGameInfo(NetManager_GetHostLink(data_027e018c));
    } else if (NetManager_GetLinkType(data_027e018c) == 3) {
        WfcLink_RequestSuspendMatch(NetManager_GetWfcLink(data_027e018c));
    }
}
#pragma thumb reset
