#include <nitro/types.h>
#include "libs/NitroSDK/wm/wm_dcf.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/wm/wm_system.h"

typedef struct UnkCtx_020df2b4 UnkCtx_020df2b4;
typedef struct UnkCtx_020df31c UnkCtx_020df31c;
typedef struct UnkWork_020df2b4 UnkWork_020df2b4;
typedef struct UnkWork_020df31c UnkWork_020df31c;

struct UnkWork_020df31c {
    u8 _0[0x10];
    u32 f10;
};

struct UnkCtx_020df31c {
    u32 _0;
    UnkWork_020df31c *work;
};

struct UnkWork_020df2b4 {
    u8 _0[0x10];
    u32 f10;
};

struct UnkCtx_020df2b4 {
    u32 _0;
    UnkWork_020df2b4 *work;
};

#pragma thumb on
s32 WM_StartDCF(void *cb, void *buf, u32 size) {
    UnkCtx_020df2b4 *c = (UnkCtx_020df2b4 *)WMi_GetSystemWork();
    s32 r;

    r = WMi_CheckStateEx(1, 8);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&c->work->f10, 4);
    if (c->work->f10 == 1) {
        return 3;
    }
    if (size < 0x10) {
        return 6;
    }
    if (buf == NULL) {
        return 6;
    }
    DC_StoreRange(buf, size);
    WMi_SetCallbackTable(0x11, (s32)cb);
    r = WMi_SendCommand(0x11, 2, buf, size);
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_SetDCFData(void *cb, const u8 *mac, void *buf, u32 size) {
    UnkCtx_020df31c *c = (UnkCtx_020df31c *)WMi_GetSystemWork();
    s32 r;
    u32 m[2];

    r = WMi_CheckStateEx(1, 11);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&c->work->f10, 4);
    if (c->work->f10 == 0) {
        return 3;
    }
    if (size > 0x5e4) {
        return 6;
    }
    DC_StoreRange(buf, size);
    WMi_SetCallbackTable(0x12, (s32)cb);
    MI_CpuCopy8(mac, m, 6);
    r = WMi_SendCommand(0x12, 4, m[0], m[1], buf, size);
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_EndDCF(s32 p0) {
    s32 t0 = WMi_GetSystemWork();
    s32 t1 = WMi_CheckStateEx(1, 0xb);
    s32 v2 = t1;
    if (t1 == 0) {
        DC_InvalidateRange((void *)(*(u32 *)((u8 *)t0 + 0x4) + 0x10), 4);
        if (*(u32 *)((u8 *)*(u32 *)((u8 *)t0 + 0x4) + 0x10) == 0) {
            return 3;
        }
        WMi_SetCallbackTable(0x13, p0);
        s32 t3 = WMi_SendCommand(0x13, 0);
        s32 v4 = t3;
        if (t3 == 0) {
            v4 = 2;
        }
        v2 = v4;
    }
    return v2;
}

#pragma thumb reset

