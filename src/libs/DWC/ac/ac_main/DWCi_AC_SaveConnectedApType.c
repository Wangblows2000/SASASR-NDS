#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

u8 DWCi_AC_ToPublicApType(u8 v);
void *WCM_GetApEssid(s32 a);
void DC_InvalidateRange(void *p, u32 n);
void DWCi_AC_GetShopSpotInfo(void *src, void *dst);
void MI_CpuFill8(void *dst, u8 val, u32 n);

void DWCi_AC_SaveConnectedApType(u8 v) {
    u8 m = sMemory_ac_main.cur[0x22];
    void *s;
    s32 i;
    u8 *cur;
    if (m == 0) {
        m = DWCi_AC_ToPublicApType(v);
    }
    sMemory_ac_main.cur[0x17] = m;
    s = WCM_GetApEssid(0);
    if (s != NULL) {
        DC_InvalidateRange(s, 0x20);
        DWCi_AC_GetShopSpotInfo(s, sMemory_ac_main.cur + 0x18);
    }
    cur = sMemory_ac_main.cur;
    for (i = 0; i < 10; i++) {
        s8 c = ((s8 *)cur)[0x18 + i];
        if (c < 0x20 || c > 0x7e) {
            MI_CpuFill8(cur + 0x18, 0, 10);
            return;
        }
    }
}

#pragma thumb reset
