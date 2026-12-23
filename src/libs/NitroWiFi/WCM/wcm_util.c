#include <nitro/types.h>
#include "libs/NitroWiFi/WCM/wcm_util.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

#pragma thumb on

BOOL WCMi_IsSameMemory(const u8 *a, const u8 *b, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

void WCM_CompareBssID(s32 p0, s32 p1) {
    WCMi_IsSameMemory((const u8 *)p0, (const u8 *)p1, 6);
}

s32 WCM_GetLinkLevel(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = WCMi_GetSystemWork();
    s32 v2 = 0;
    if (t1 != 0) {
        s32 t3 = *(u8 *)((u8 *)t1 + 0x12de);
        s32 v4 = v2;
        if (t3 == 9) {
            ((s32 (*)())WCMi_GetRssiAverage)(t3, 0x12de);
            s32 t5 = ((s32 (*)())WcmGetLinkLevel)();
            v4 = t5;
        }
        v2 = v4;
    }
    OS_RestoreInterrupts(t0);
    return v2;
}

s32 WcmGetLinkLevel(s32 p0) {
    WCMi_GetSystemWork();
    if ((u32)(s32)p0 >= (u32)0x1c) {
        return 3;
    }
    if ((u32)(s32)p0 >= (u32)0x16) {
        return 2;
    }
    s32 v0 = 1;
    if ((u32)(s32)p0 < (u32)0x10) {
        v0 = 0;
    }
    return v0;
}

u8 WCMi_GetRssiAverage(void) {
    int sum = 0;
    u8 cnt = wcmRssiIndex;
    int i;
    if (cnt > 16) {
        for (i = 0; i < 16; i++) {
            sum += wcmRssi[i];
        }
        sum /= 16;
    } else if (cnt != 0) {
        for (i = 0; i < cnt; i++) {
            sum += wcmRssi[i];
        }
        sum /= cnt;
    }
    return sum;
}

void WCMi_ShelterRssi(s32 x) {
    u8 v;
    u8 n;
    WCMi_GetSystemWork();
    if (x & 2) {
        v = x >> 2;
    } else {
        v = (x >> 2) + 25;
    }
    n = wcmRssiIndex;
    wcmRssi[n % 16] = v;
    if (n >= 16) {
        wcmRssiIndex = (n + 1) % 16 + 16;
    } else {
        wcmRssiIndex = n + 1;
    }
}

#pragma thumb reset

