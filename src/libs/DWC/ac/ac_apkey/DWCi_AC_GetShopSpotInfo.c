#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210c09c[];
void DWCi_AC_DecodeShopSsid(const void *src, u8 *out);
s32 memcmp(const void *a, const void *b, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

void DWCi_AC_GetShopSpotInfo(const void *src, void *dst) {
    u8 buf[0x18];
    DWCi_AC_DecodeShopSsid(src, buf);
    if (memcmp(buf, data_0210c09c, 8) == 0) {
        MI_CpuCopy8(buf + 8, dst, 10);
    }
}

#pragma thumb reset
