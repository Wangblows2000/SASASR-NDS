#include <nitro/types.h>

#pragma thumb on

extern u8 kZeroAddress_dwc_bm_init[];
BOOL DWC_BACKUPlCheckSsid(const void *p);
s32 memcmp(const void *a, const void *b, u32 n);
BOOL DWC_BACKUPlCheckAddress(const void *p);
void DWCi_BACKUPlConvMaskAddr(s32 bits, u8 *out);
BOOL DWC_BACKUPlCheckIp(const void *a, const void *b);

BOOL checkAp(u8 *c) {
    u8 mask[4];
    if (c[0xe7] == 0xff) {
        return TRUE;
    }
    if (c[0xe7] > 2) {
        return FALSE;
    }
    if (!DWC_BACKUPlCheckSsid(c + 0x40)) {
        return FALSE;
    }
    if (memcmp(c + 0xc0, kZeroAddress_dwc_bm_init, 4) != 0) {
        if (!DWC_BACKUPlCheckAddress(c + 0xc4)) {
            return FALSE;
        }
        if (c[0xd0] > 0x20) {
            return FALSE;
        }
        DWCi_BACKUPlConvMaskAddr(c[0xd0], mask);
        if (!DWC_BACKUPlCheckIp(c + 0xc0, mask)) {
            return FALSE;
        }
    }
    if (memcmp(c + 0xc8, kZeroAddress_dwc_bm_init, 4) != 0) {
        if (!DWC_BACKUPlCheckAddress(c + 0xc8) && !DWC_BACKUPlCheckAddress(c + 0xcc)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
