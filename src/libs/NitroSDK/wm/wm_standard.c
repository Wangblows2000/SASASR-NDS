#include <nitro/types.h>
#include "libs/NitroSDK/wm/wm_standard.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/wm/wm_ds.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_system.h"

typedef struct UnkWork_020dea9c UnkWork_020dea9c;
typedef struct UnkWork_020deb64 UnkWork_020deb64;

struct UnkWork_020dea9c {
    u32 f00;    /* 0x00 */
    u32 f04;    /* 0x04 */
    u8 pad08[8];
    u32 f10;    /* 0x10 */
};

struct UnkWork_020deb64 {
    u32 f00;    /* 0x00 */
    u32 f04;    /* 0x04 */
    u8 pad08[8];
    u32 f10;    /* 0x10 */
};

#pragma thumb on

void WM_Enable(s32 p0) {
    WMi_EnableEx(p0, 0);
}

s32 WMi_EnableEx(u32 cb, u32 arg) {
    s32 r = WMi_CheckStateEx(1, 0);
    if (r == 0) {
        UnkWork_020dea9c *w;
        WMi_SetCallbackTable(3, cb);
        WMi_InsertSleepCallback();
        w = (UnkWork_020dea9c *)WMi_GetSystemWork();
        r = WMi_SendCommand(3, 4, w->f00, w->f04, w->f10, arg);
        if (r == 0) {
            r = 2;
        }
    }
    return r;
}

s32 WM_Disable(s32 p0) {
    s32 t0 = WMi_CheckStateEx(1, 1);
    s32 v1 = t0;
    if (t0 == 0) {
        WMi_SetCallbackTable(4, p0);
        s32 t2 = WMi_SendCommand(4, 0);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

s32 WM_PowerOn(s32 p0) {
    s32 t0 = WMi_CheckStateEx(1, 1);
    s32 v1 = t0;
    if (t0 == 0) {
        WMi_SetCallbackTable(5, p0);
        s32 t2 = WMi_SendCommand(5, 0);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

s32 WM_PowerOff(s32 p0) {
    s32 t0 = WMi_CheckStateEx(1, 2);
    s32 v1 = t0;
    if (t0 == 0) {
        WMi_SetCallbackTable(6, p0);
        s32 t2 = WMi_SendCommand(6, 0);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

void WM_Initialize(s32 p0, s32 p1, s32 p2) {
    WMi_InitializeEx(p0, p1, p2, 0);
}

s32 WMi_InitializeEx(u32 a, u32 cb, u32 b, u32 arg) {
    s32 r = WM_Init(a, b);
    if (r == 0) {
        UnkWork_020deb64 *w;
        WMi_SetCallbackTable(0, cb);
        WMi_InsertSleepCallback();
        w = (UnkWork_020deb64 *)WMi_GetSystemWork();
        r = WMi_SendCommand(0, 4, w->f00, w->f04, w->f10, arg);
        if (r == 0) {
            r = 2;
        }
    }
    return r;
}

s32 WM_Reset(s32 p0) {
    s32 t0 = WMi_CheckIdle();
    s32 v1 = t0;
    if (t0 == 0) {
        WMi_SetCallbackTable(1, p0);
        s32 t2 = WMi_SendCommand(1, 0);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

s32 WM_End(s32 p0) {
    s32 t0 = WMi_CheckStateEx(1, 2);
    s32 v1 = t0;
    if (t0 == 0) {
        WMi_SetCallbackTable(2, p0);
        s32 t2 = WMi_SendCommand(2, 0);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

s32 WM_SetParentParameter(u32 cb, WMParentParam *p) {
    s32 r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    if (p == NULL) {
        return 6;
    }
    if (p->userGameInfoLength != 0 && p->userGameInfo == NULL) {
        return 6;
    }
    if (p->parentMaxSize + (p->KS_Flag ? 0x2a : 0) > 0x200 || p->childMaxSize + (p->KS_Flag ? 6 : 0) > 0x200) {
        return 6;
    }
    WmCheckParentParameter(p);
    WMi_SetCallbackTable(7, cb);
    DC_StoreRange(p, 0x40);
    if (p->userGameInfoLength != 0) {
        DC_StoreRange(p->userGameInfo, p->userGameInfoLength);
    }
    r = WMi_SendCommand(7, 1, p);
    if (r == 0) {
        r = 2;
    }
    return r;
}

BOOL WmCheckParentParameter(WMParentParam *p) {
    if (p->userGameInfoLength > 0x70) {
        return FALSE;
    }
    if (p->beaconPeriod < 10 || p->beaconPeriod > 1000) {
        return FALSE;
    }
    if (p->channel < 1 || p->channel > 14) {
        return FALSE;
    }
    return TRUE;
}

s32 WMi_StartParentEx(void *cb, u32 arg) {
    s32 r;
    WMArm9Buf *w;

    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    w = (WMArm9Buf *)WMi_GetSystemWork();
    w->myAid = 0;
    w->connectedAidBitmap = 0;
    WMi_SetCallbackTable(8, (s32)cb);
    r = WMi_SendCommand(8, 1, arg);
    if (r == 0) {
        r = 2;
    }
    return r;
}

void WM_StartParent(s32 p0) {
    WMi_StartParentEx((void *)p0, 1);
}

s32 WM_EndParent(s32 p0) {
    s32 t0 = WMi_CheckStateEx(1, 7);
    s32 v1 = t0;
    if (t0 == 0) {
        WMi_SetCallbackTable(9, p0);
        s32 t2 = WMi_SendCommand(9, 0);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

s32 WM_StartScanEx(void *cb, const WMScanExParam *p) {
    s32 r;
    WMStartScanExReq req;
    u16 mode;

    r = WMi_CheckStateEx(3, 2, 3, 5);
    if (r != 0) {
        return r;
    }
    if (p == NULL) {
        return 6;
    }
    if (p->scanBuf == 0) {
        return 6;
    }
    if (p->scanBufSize > 0x400) {
        return 6;
    }
    if (p->ssidLength > 0x20) {
        return 6;
    }
    mode = p->scanType;
    if (mode != 0 && mode != 1 && mode != 2 && mode != 3) {
        return 6;
    }
    if ((u16)(mode + 0xfffe) <= 1 && p->ssidMatchLength > 0x20) {
        return 6;
    }
    WMi_SetCallbackTable(0x26, (s32)cb);
    req.apiid = 0x26;
    req.channelList = p->channelList;
    req.scanBuf = p->scanBuf;
    req.scanBufSize = p->scanBufSize;
    req.maxChannelTime = p->maxChannelTime;
    MI_CpuCopy8(p->bssid, req.bssid, 6);
    req.scanType = p->scanType;
    req.ssidMatchLength = p->ssidMatchLength;
    req.ssidLength = p->ssidLength;
    MI_CpuCopy8(p->ssid, req.ssid, 0x20);
    r = WMi_SendCommandDirect((s32)&req, sizeof(req));
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_EndScan(s32 p0) {
    s32 t0 = WMi_CheckStateEx(1, 5);
    s32 v1 = t0;
    if (t0 == 0) {
        WMi_SetCallbackTable(0xb, p0);
        s32 t2 = WMi_SendCommand(0xb, 0);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

s32 WM_StartConnectEx(void *cb, u16 *buf, void *data, u32 a, u16 b) {
    s32 r;
    WMArm9Buf *w;
    WMStartConnectReq req;

    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    if (buf == NULL) {
        return 6;
    }
    DC_StoreRange(buf, *buf * 2);
    w = (WMArm9Buf *)WMi_GetSystemWork();
    w->myAid = 0;
    w->connectedAidBitmap = 0;
    WMi_SetCallbackTable(0xc, (s32)cb);
    req.apiid = 0xc;
    req.bssDesc = (WMBssDesc *)buf;
    if (data != NULL) {
        MI_CpuCopy8(data, req.ssid, 0x18);
    } else {
        MI_CpuFill8(req.ssid, 0, 0x18);
    }
    req.powerSave = a;
    req.authMode = b;
    r = WMi_SendCommandDirect((s32)&req, 0x28);
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_Disconnect(void *cb, u32 ch) {
    WMArm9Buf *c = (WMArm9Buf *)WMi_GetSystemWork();
    s32 r;

    r = WMi_CheckStateEx(5, 7, 9, 8, 10, 11);
    if (r != 0) {
        return r;
    }
    if (c->status->state == 7 || c->status->state == 9) {
        if (ch < 1 || ch > 15) {
            return 6;
        }
        DC_InvalidateRange(&c->status->childBitmap, 2);
        if (!(c->status->childBitmap & (1 << ch))) {
            return 7;
        }
    } else if (ch != 0) {
        return 6;
    }
    WMi_SetCallbackTable(0xd, (s32)cb);
    r = WMi_SendCommand(0xd, 1, 1 << ch);
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_DisconnectChildren(void *cb, u16 mask) {
    WMArm9Buf *c = (WMArm9Buf *)WMi_GetSystemWork();
    s32 r;

    r = WMi_CheckStateEx(2, 7, 9);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&c->status->childBitmap, 2);
    if (!((c->status->childBitmap & mask) & 0xfffe)) {
        return 7;
    }
    WMi_SetCallbackTable(0xd, (s32)cb);
    r = WMi_SendCommand(0xd, 1, mask);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset

