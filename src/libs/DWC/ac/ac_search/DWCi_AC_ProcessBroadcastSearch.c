#include <nitro/types.h>

#pragma thumb on

extern u8 WCM_Bssid_Any[];
extern u8 WCM_Essid_Any[];
extern u32 kChannelOptions_ac_search[];
u64 OS_GetTick(void);
u64 _ll_udiv(u64 a, u64 b);
s8 DWCi_AC_GetNextChannel(s8 v);
u32 DWCi_AC_GoToNextSearch(u8 *o, u32 st);
void WCM_SearchAsync(void *a, void *b, u32 c);

u32 DWCi_AC_ProcessBroadcastSearch(u8 *o) {
    u64 ms = _ll_udiv((OS_GetTick() - *(u64 *)(o + 0xcb0)) << 6, 0x82ea);
    if (ms >= *(u16 *)(o + 0xd22)) {
        o[0xd11] = DWCi_AC_GetNextChannel((s8)o[0xd11]);
        if ((s8)o[0xd11] == -1) {
            return DWCi_AC_GoToNextSearch(o, 3);
        }
        *(u64 *)(o + 0xcb0) = OS_GetTick();
        WCM_SearchAsync(WCM_Bssid_Any, WCM_Essid_Any, kChannelOptions_ac_search[(s8)o[0xd11]] | 0x200000);
    }
    return 3;
}

#pragma thumb reset
