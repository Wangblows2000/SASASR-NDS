#include <nitro/types.h>

extern void *data_027e018c;
s32 NetManager_GetLinkType(void *);
void *NetManager_GetWfcLink(void *);
void *NetManager_GetHostLink(void *);
void WirelessHostLink_RequestOpenEntry(void *);
void WirelessHostLink_RequestUpdateGameInfo(void *);
void WfcLink_RequestResumeMatch(void *);

#pragma thumb on
void ScriptNet_OpenEntry(void)
{
    if (NetManager_GetLinkType(data_027e018c) == 1) {
        WirelessHostLink_RequestOpenEntry(NetManager_GetHostLink(data_027e018c));
        WirelessHostLink_RequestUpdateGameInfo(NetManager_GetHostLink(data_027e018c));
    } else if (NetManager_GetLinkType(data_027e018c) == 3) {
        WfcLink_RequestResumeMatch(NetManager_GetWfcLink(data_027e018c));
    }
}
#pragma thumb reset
