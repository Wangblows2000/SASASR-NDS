// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

void WCM_LockApList(s32 lock);
s32 WCM_CountApList(void);
void *WCM_PointApList(u16 idx);
void MIi_CpuCopy32(const void *src, void *dst, u32 n);

s32 RakuRaku_WcmCopyApList(u8 *buf, s32 max) {
    s32 n;
    s32 i;
    WCM_LockApList(1);
    n = WCM_CountApList();
    if (n > 0) {
        for (i = 0; i < n; i++) {
            if (i >= max) {
                break;
            }
            MIi_CpuCopy32(WCM_PointApList(i), buf, 0xc0);
            buf += 0xc0;
        }
    }
    WCM_LockApList(0);
    return n;
}

#pragma thumb reset
