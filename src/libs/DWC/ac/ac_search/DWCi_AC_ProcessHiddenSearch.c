#include <nitro/types.h>
#include <w60/blk10.h>

#pragma thumb on

extern u8 WCM_Bssid_Any[];
extern u32 kChannelOptions_ac_search[];
u64 OS_GetTick(void);
u64 _ll_udiv(u64 a, u64 b);
s8 DWCi_AC_GetHiddenChannel(void);
void WCM_SearchAsync(void *a, void *b, u32 c);
s32 DWCi_AC_GoToNextSearch(W60Blk10 *o, s32 st);

s32 DWCi_AC_ProcessHiddenSearch(W60Blk10 *o) {
    u64 ms = _ll_udiv((OS_GetTick() - o->tick) << 6, 0x82ea);

    if (ms >= o->timeout || o->slot[o->idx].lo == 1) {
        o->slot[o->idx].lo = 0;
        o->idx++;
        if (o->cnt <= o->idx) {
            o->round++;
            o->idx = 0;
            o->sel = DWCi_AC_GetHiddenChannel();
        }
        if (o->sel < 0) {
            o->round = 0;
            return DWCi_AC_GoToNextSearch(o, 5);
        }
        o->tick = OS_GetTick();
        WCM_SearchAsync(WCM_Bssid_Any, o->slot[o->idx].data, 0x300000 | kChannelOptions_ac_search[o->sel]);
    }
    return 5;
}

#pragma thumb reset
