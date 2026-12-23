#include <nitro/types.h>

void DWCi_AC_DecodeShopSsid(const void *src, u8 *out);
void DWCi_AC_HashToWepKey(u8 *buf, void *b);

#pragma thumb on
void DWCi_AC_MakeShopWepKey(const void *a, void *b) {
    u8 buf[0x18];
    DWCi_AC_DecodeShopSsid(a, buf);
    DWCi_AC_HashToWepKey(buf, b);
}
#pragma thumb reset
