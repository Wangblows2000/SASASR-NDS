#include <nitro/types.h>
#include <w29/slot364.h>

#pragma thumb on

typedef struct {
    u8 f0[0x14];
} UnkTmp_w29_14;

void MIi_CpuClear16(u16 v, void *dst, u32 size);
void DWCi_AUTH_GetNewWiFiInfo(UnkTmp_w29_14 *t);
void *DWCi_BACKUPlConvWifiInfo(UnkTmp_w29_14 *t);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void DWCUtilConfig_WriteSlot(s32 i);

void DWCUtilConfig_EraseAll(void) {
    UnkTmp_w29_14 tmp;
    s32 i;
    void *p;
    MIi_CpuClear16(0, sWork_util_config->s, sizeof(UnkSlot_w29_100) * 4);
    for (i = 0; i < 3; i++) {
        sWork_util_config->s[i].b.fe7 = 0xff;
    }
    DWCi_AUTH_GetNewWiFiInfo(&tmp);
    p = DWCi_BACKUPlConvWifiInfo(&tmp);
    for (i = 0; i < 2; i++) {
        MI_CpuCopy8(p, sWork_util_config->s[i].u.ff0, 0xe);
    }
    for (i = 0; i < 4; i++) {
        DWCUtilConfig_WriteSlot(i);
    }
}

#pragma thumb reset
