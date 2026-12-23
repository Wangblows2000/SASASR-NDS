// data: 0x0210c0c4-0x0210c0e0
#include <nitro/types.h>
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"

/* Module at 0x020711d4..: global sAuth_dwc_auth holds a pointer to a large
 * context block at +4. */

#define W24_CTX (sAuth_dwc_auth.ctx)
#define W24_U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define W24_S32(p, o) (*(s32 *)((u8 *)(p) + (o)))

#pragma thumb on

UnkStruct_0210c0c4 gAuthHttpParam_dwc_auth = { data_0210c0c0, 0, 0x1000, 0, 0, 0, 20000 };

static inline void setup(void) {
    u8 *c;
    if (strcmp(gAuthHttpParam_dwc_auth.name, data_0210c0e0)) {
        gAuthHttpParam_dwc_auth.f14 = 1;
    }
    c = W24_CTX;
    gAuthHttpParam_dwc_auth.fc = W24_U32(c, 0x120c);
    gAuthHttpParam_dwc_auth.f10 = W24_U32(c, 0x1210);
}

s32 DWCi_Auth_StartRequest(s32 mode) {
    u8 *c;
    setup();
    if (DWC_Http_Create((W60Obj_02072094 *)W24_U32(W24_CTX, 0x1314), (DWCHttpParam *)(u32)&gAuthHttpParam_dwc_auth)) {
        return 4;
    }
    if (mode == 1) {
        DWCi_BM_GetWiFiInfo((UnkStruct_02073dec *)sWiFiInfo_dwc_auth);
    }
    c = W24_CTX;
    W24_U32(W24_CTX, 0x1004) = DWCi_Auth_AddLoginItems((void *)W24_U32(c, 0x1314), c + 0x1200, (const u16 *)(c + 0x11cc));
    if (W24_U32(W24_CTX, 0x1004) != 0) {
        return 4;
    }
    if (DWC_Http_FinishHeader((u8 *)W24_U32(W24_CTX, 0x1314))) {
        return 4;
    }
    DWC_Http_StartThread((u8 *)W24_U32(W24_CTX, 0x1314), OS_GetThreadPriority((u8 *)OSi_ThreadInfo.f4) - 1);
    return 0;
}

#pragma thumb reset
