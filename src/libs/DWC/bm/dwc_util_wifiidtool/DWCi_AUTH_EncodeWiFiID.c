#include <nitro/types.h>

#pragma thumb on

extern u8 kNibbleTable_dwc_util_wifiidtool[];
extern u8 kBytePermutation_dwc_util_wifiidtool[];
void MI_CpuCopy8(const void *src, void *dst, u32 n);

u64 DWCi_AUTH_EncodeWiFiID(u32 a, u32 b, u32 c, u32 d) {
    union {
        u64 v;
        u8 b[8];
    } u;
    u8 tmp[8];
    s32 i;

    u.v = (((u64)a & 0xffff) << 27) | ((((u64)b & 0xffffff) << 3) | (((u64)d & 3) | (((u64)c & 1) << 2)));
    for (i = 0; i < 6; i++) {
        u.b[i] ^= 0xd6;
    }
    for (i = 0; i < 5; i++) {
        u.b[i] = (kNibbleTable_dwc_util_wifiidtool[(u.b[i] >> 4) & 0xf] << 4) | kNibbleTable_dwc_util_wifiidtool[u.b[i] & 0xf];
    }
    MI_CpuCopy8(&u, tmp, 8);
    for (i = 0; i < 5; i++) {
        u.b[kBytePermutation_dwc_util_wifiidtool[i]] = tmp[i];
    }
    u.b[7] = 0;
    u.b[6] = 0;
    u.b[5] &= 7;
    u.v <<= 1;
    u.b[0] |= (u.b[5] >> 3) & 1;
    for (i = 0; i < 6; i++) {
        u.b[i] ^= 0x67;
    }
    u.b[7] = 0;
    u.b[6] = 0;
    u.b[5] &= 7;
    return u.v;
}

#pragma thumb reset
