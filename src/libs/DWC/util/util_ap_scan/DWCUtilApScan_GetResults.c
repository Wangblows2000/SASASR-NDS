#include <nitro/types.h>
#include <w29/wm360.h>

#pragma thumb on

extern u8 kZeroBssid_util_ap_scan[];
s32 memcmp(const void *a, const void *b, u32 n);

s32 DWCUtilApScan_GetResults(UnkEntry_w29_2a **out) {
    s32 n = 0;
    UnkEntry_w29_2a *base = sWork_util_ap_scan->f1300;
    s32 i;
    *out = base;
    for (i = 0; i < 20; i++) {
        if (memcmp(base[i].f20, kZeroBssid_util_ap_scan, 6) != 0) {
            n++;
        }
    }
    return n;
}

#pragma thumb reset
