#include <nitro/types.h>

#pragma thumb on

extern u8 WCM_Bssid_Any[];
extern u8 WCM_Essid_Any[];
extern u32 kChannelOptions_ac_search[];
u64 OS_GetTick(void);
s8 DWCi_AC_GetFirstChannel(s32 a);
void WCM_SearchAsync(void *a, void *b, u32 c);

u32 DWCi_AC_StartFirstSearch(u8 *o) {
    *(u64 *)(o + 0xcb0) = OS_GetTick();
    o[0xd11] = DWCi_AC_GetFirstChannel(0);
    *(u64 *)(o + 0xcb0) = OS_GetTick();
    WCM_SearchAsync(WCM_Bssid_Any, WCM_Essid_Any, kChannelOptions_ac_search[(s8)o[0xd11]] | 0x200000);
    return 3;
}

#pragma thumb reset
