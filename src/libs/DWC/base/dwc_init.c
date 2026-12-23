#include <nitro/types.h>
#include "libs/DWC/base/dwc_init.h"
#include "libs/DWC/auth/dwc_naslogin.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/bm/dwc_bm_init.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/init/crt0.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/rtc/external.h"

#pragma thumb on

void DWC_InitForProduction(s32 p0, s32 p1, s32 p2, s32 p3) {
    ((s32 (*)())OSi_ReferSymbol)(0x2000bd4);
    DWCi_Init(1, (const char *)p0, p1, p2, p3);
}

s32 DWCi_Init(u32 a, const char *name, u32 c, u32 d, u32 e) {
    s32 r;
    void *buf;
    s32 ret;
    BOOL done;
    done = FALSE;

    DWC_SetMemFunc(d, e);
    OS_InitTick();
    OS_InitAlarm();
    RTC_Init();
    buf = ((void * (*)(s32, u32))DWC_Alloc)(2, 0x700);
    if (buf == NULL) {
        return 4;
    }
    r = ((s32 (*)(void))DWC_BM_Init)();
    if (DWC_Auth_CheckWiFiIDNeedCreate()) {
        DWCi_AUTH_MakeWiFiID(buf);
        done = TRUE;
    }
    ((void (*)(s32, void *, u32))DWC_Free)(2, buf, 0);
    ret = 2;
    if (r < 0) {
        if (!done) {
            ret = 3;
        }
    } else {
        ret = 1;
        if (!done) {
            ret = 0;
        }
    }
    DWC_Auth_SetServerType(a);
    (*(u32 *)sInitState_dwc_init) = c;
    gsMemoryCallbacksSet((s32)DWCi_GsMalloc, (s32)DWCi_GsFree, (s32)DWCi_GsRealloc, (s32)DWCi_GsMemalign);
    if (name != NULL) {
        strcpy(gcd_gamename, name);
    }
    if (a == 0) {
        { u8 *d = StatsServerHostname; const u8 *s = (const u8 *)&data_0210d3b4; u32 n = 0x13; do { *d++ = *s++; } while (--n); }
    } else {
        { u8 *d = StatsServerHostname; const u8 *s = (const u8 *)&data_0210d3c8; u32 n = 0x1e; do { *d++ = *s++; } while (--n); }
    }
    DWCi_SetInitialized(1);
    return ret;
}

s32 DWCi_GetGameCode(void) {
    return *(u32 *)sInitState_dwc_init;
}

void DWCi_SetInitialized(s32 p0) {
    *(u32 *)((u8 *)sInitState_dwc_init + 0x4) = p0;
}

#pragma thumb reset

