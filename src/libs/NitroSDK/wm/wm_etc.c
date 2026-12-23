#include <nitro/types.h>
#include "libs/NitroSDK/wm/wm_etc.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/wm/wm_system.h"

#pragma thumb on

s32 WM_SetWEPKey(s32 p0, s32 p1, s32 p2) {
    s32 t0 = WMi_CheckIdle();
    s32 v1 = t0;
    if (t0 == 0) {
        if ((u32)(s32)p1 > (u32)3) {
            return 6;
        }
        if ((s32)p1 != 0) {
            if ((s32)p2 == 0) {
                return 6;
            }
            DC_StoreRange((void *)p2, 0x50);
        }
        WMi_SetCallbackTable(0x14, p0);
        s32 t2 = WMi_SendCommand(0x14, 2, p1, p2);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

s32 WM_SetWEPKeyEx(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = WMi_CheckIdle();
    s32 v1 = t0;
    if (t0 == 0) {
        if ((u32)(s32)p1 > (u32)3) {
            return 6;
        }
        if ((s32)p1 != 0) {
            if ((s32)p3 == 0) {
                return 6;
            }
            DC_StoreRange((void *)p3, 0x50);
        }
        WMi_SetCallbackTable(0x27, p0);
        s32 t2 = WMi_SendCommand(0x27, 3, p1, p3, p2);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

s32 WM_SetGameInfo(void *cb, const void *src, u32 len, u32 a, u16 b, u8 c) {
    s32 r;

    r = WMi_CheckStateEx(2, 7, 9);
    if (r != 0) {
        return r;
    }
    if (src == NULL) {
        return 6;
    }
    if (len > 0x70) {
        return 6;
    }
    MIi_CpuCopy16(src, sGameInfo_wm_etc, len);
    DC_StoreRange(sGameInfo_wm_etc, len);
    WMi_SetCallbackTable(0x18, (s32)cb);
    r = WMi_SendCommand(0x18, 5, sGameInfo_wm_etc, len, a, b, c);
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_SetBeaconIndication(s32 p0, s32 p1) {
    s32 t0 = WMi_CheckIdle();
    s32 v1 = t0;
    if (t0 == 0) {
        if ((s32)p1 != 0) {
            if ((s32)p1 != 1) {
                return 6;
            }
        }
        WMi_SetCallbackTable(0x19, p0);
        s32 t2 = WMi_SendCommand(0x19, 1, p1);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

s32 WM_SetLifeTime(void *cb, u32 a, u32 b, u32 c, u16 d) {
    s32 r;

    r = WMi_CheckIdle();
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0x1d, (s32)cb);
    r = WMi_SendCommand(0x1d, 4, a, b, c, d);
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_MeasureChannel(void *cb, u16 a, u16 b, u16 c, u16 d) {
    s32 r;
    WMMeasureChannelReq req;

    WMi_GetSystemWork();
    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0x1e, (s32)cb);
    req.apiid = 0x1e;
    req.ccaMode = a;
    req.edThreshold = b;
    req.channel = c;
    req.measureTime = d;
    r = WMi_SendCommandDirect((s32)&req, 10);
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_SetEntry(s32 p0, s32 p1) {
    s32 t0 = WMi_CheckStateEx(2, 7, 9);
    s32 v1 = t0;
    if (t0 == 0) {
        WMi_SetCallbackTable(0x21, p0);
        s32 t2 = WMi_SendCommand(0x21, 1, p1);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

#pragma thumb reset

