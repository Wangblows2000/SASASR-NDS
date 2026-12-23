#include <nitro/types.h>

#pragma thumb on

void MIi_CpuClear16(u32 v, void *p, u32 n);
BOOL DWCi_AUTH_GetNewWiFiInfo(void *info);
u8 *DWCi_BACKUPlConvWifiInfo(void *info);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

s32 init_dwc_bm_init(u8 *buf) {
    u8 info[0x14];
    s32 i;
    u8 *src;
    MIi_CpuClear16(0, buf, 0x400);
    for (i = 0; i < 3; i++) {
        buf[i * 0x100 + 0xe7] = 0xff;
    }
    DWCi_AUTH_GetNewWiFiInfo(info);
    src = DWCi_BACKUPlConvWifiInfo(info);
    for (i = 0; i < 2; i++) {
        MI_CpuCopy8(src, buf + i * 0x100 + 0xf0, 0xe);
    }
    return 0;
}

#pragma thumb reset
