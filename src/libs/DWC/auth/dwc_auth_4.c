#include <nitro/types.h>
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/DWC/auth/dwc_auth_items.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/wstring.h"
#include "libs/NitroSDK/os/os_mutex.h"

/* Module at 0x020711d4..: global sAuth_dwc_auth holds a pointer to a large
 * context block at +4. */

#define W24_CTX (sAuth_dwc_auth.ctx)
#define W24_U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define W24_S32(p, o) (*(s32 *)((u8 *)(p) + (o)))

#pragma thumb on

s32 DWCi_Auth_AddLoginItems(void *a, const char *b, const u16 *c) {
    u8 buf[0x94];

    if (*(u64 *)((u8 *)&sAuth_dwc_auth + 0xc) == 0) {
        if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(a, data_0210c160, data_0210c154, strlen(data_0210c154))) {
            return 8;
        }
    } else {
        if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(a, data_0210c160, data_0210c168, strlen(data_0210c168))) {
            return 8;
        }
        if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(a, data_0210c170, b, strlen(b))) {
            return 8;
        }
    }
    if (!DWCi_Auth_MakeConsoleInfo(buf, (DWCWiFiInfo *)sWiFiInfo_dwc_auth)) {
        return 5;
    }
    if (!DWCi_Auth_AddConsoleItems(a, buf, gIsHotspotRedirected_dwc_netcheck)) {
        return 8;
    }
    if (sAuth_dwc_auth.f0 == 1) {
        if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(a, data_0210c17c, data_0210c178, strlen(data_0210c178))) {
            return 8;
        }
    }
    if (wcslen(c) != 0) {
        if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(a, data_0210c184, c, wcslen(c) * 2)) {
            return 8;
        }
    }
    return 0;
}

void DWCi_Auth_SetError(s32 p0) {
    OS_LockMutex((OSMutex *)(*(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4) + 0x13d8));
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4);
    *(u32 *)((u8 *)t0 + 0x1004) = p0;
    ((s32 (*)())OS_UnlockMutex)((*(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4) + 0x13d8), t0);
}

s32 DWC_Auth_GetServerType(void) {
    s32 t0 = *(u32 *)((u8 *)&gAuthHttpParam_dwc_auth);
    s32 t1 = strcmp((const char *)*(u32 *)((u8 *)&gAuthHttpParam_dwc_auth), data_0210c0e0);
    if (t1 == 0) {
        return 1;
    }
    s32 t2 = strcmp((const char *)t0, data_0210c190);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = strcmp((const char *)t0, data_0210c1b8);
    if (t3 == 0) {
        return 2;
    }
    return 1;
}

#pragma thumb reset

