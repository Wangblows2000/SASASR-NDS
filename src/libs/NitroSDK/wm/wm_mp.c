#include <nitro/types.h>
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/wm/wm_ds.h"
#include "libs/NitroSDK/wm/wm_sync.h"
#include "libs/NitroSDK/wm/wm_system.h"

typedef struct UnkParam_020df084 UnkParam_020df084;
typedef struct UnkParam_020df0e8 UnkParam_020df0e8;
typedef struct UnkReq_020def88 UnkReq_020def88;
typedef struct UnkReq_020df124 UnkReq_020df124;

struct UnkReq_020df124 {
    u16 cmd;
    u16 _2;
    u8 param[0x1c];
};

struct UnkParam_020df0e8 {
    u32 mask;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
};

struct UnkParam_020df084 {
    u32 mask;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
};

struct UnkReq_020def88 {
    u16 cmd;
    u16 _2;
    u16 *recvBuf;     /* 0x04 */
    u32 recvSize;     /* 0x08 */
    u16 *sendBuf;     /* 0x0c */
    u32 sendSize;     /* 0x10 */
    u8 _14[0x1c];
    u8 tmp[0x10];     /* 0x30 */
};

#pragma thumb on
s32 WMi_StartMP(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, const void *tmp) {
    WMStatus *w = ((WMArm9Buf * (*)(void))WMi_GetSystemWork)()->status;
    s32 r;
    s32 sz;
    UnkReq_020def88 req;

    r = WMi_CheckStateEx(2, 7, 8);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&w->aid, 2);
    DC_InvalidateRange(&w->unk_c6, 2);
    if (w->aid != 0 && w->unk_c6 != 1) {
        return 3;
    }
    DC_InvalidateRange(&w->isMpStarted, 4);
    if (w->isMpStarted == 1) {
        return 3;
    }
    if (recvSize & 0x3f) {
        return 6;
    }
    sz = sendSize;
    if (sz & 0x1f) {
        return 6;
    }
    DC_InvalidateRange(&w->mpIgnoreSizePrecheck, 2);
    if (w->mpIgnoreSizePrecheck == 0) {
        if (recvSize < ((s32 (*)(void))WM_GetMPReceiveBufferSize)()) {
            return 6;
        }
        if (sz < WM_GetMPSendBufferSize()) {
            return 6;
        }
    }
    WMi_SetCallbackTable(0xe, (s32)cb);
    MIi_CpuClear32(0, &req, sizeof(req));
    req.cmd = 0xe;
    req.recvBuf = recvBuf;
    req.recvSize = (u32)recvSize >> 1;
    req.sendBuf = sendBuf;
    req.sendSize = sendSize;
    MIi_CpuClear32(0, req._14, sizeof(req._14));
    MIi_CpuCopy32(tmp, req.tmp, sizeof(req.tmp));
    r = WMi_SendCommandDirect((s32)&req, sizeof(req));
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_StartMPEx(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, u16 a, u16 b, BOOL c, BOOL d, BOOL e, BOOL f) {
    UnkParam_020df084 p;

    MIi_CpuClear32(0, &p, 0x10);
    p.mask = 0x1e03;
    p.f4 = a;
    p.f6 = a;
    p.fa = b;
    p.fc = c;
    p.fd = d;
    p.fe = f;
    if (e && a) {
        p.mask |= 4;
        p.f8 = a;
    }
    return WMi_StartMP(cb, recvBuf, recvSize, sendBuf, sendSize, &p);
}

s32 WM_StartMP(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, u16 a) {
    UnkParam_020df0e8 p;

    MIi_CpuClear32(0, &p, 0x10);
    p.mask = 3;
    p.f4 = a;
    p.f6 = a;
    return WMi_StartMP(cb, recvBuf, recvSize, sendBuf, sendSize, &p);
}

s32 WM_SetMPParameter(void *cb, const void *param) {
    s32 r;
    UnkReq_020df124 req;

    WMi_GetSystemWork();
    r = WMi_CheckInitialized();
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0x23, (s32)cb);
    MIi_CpuClear32(0, &req, 0x20);
    req.cmd = 0x23;
    MIi_CpuCopy32(param, req.param, 0x1c);
    r = WMi_SendCommandDirect((s32)&req, 0x20);
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_SetMPFrequency(void *cb, u16 a) {
    WMMPParam p;

    MIi_CpuClear32(0, &p, 0x1c);
    p.mask = 3;
    p.minFrequency = a;
    p.frequency = a;
    return WM_SetMPParameter(cb, &p);
}

s32 WM_SetMPDataToPortEx(void *cb, void *arg, u16 *data, u16 size, u16 a, u16 b, u16 c) {
    u32 ok = 1;
    WMStatus *w = ((WMArm9Buf * (*)(void))WMi_GetSystemWork)()->status;
    s32 r;

    r = WMi_CheckStateEx(2, 9, 10);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&w->aid, 2);
    if (w->aid == 0) {
        DC_InvalidateRange(&w->childBitmap, 2);
        ok = w->childBitmap;
        DC_InvalidateRange(&w->unk_86, 2);
    }
    if (data == NULL) {
        return 6;
    }
    if (ok == 0) {
        return 7;
    }
    DC_InvalidateRange(&w->mpSendBuf, 2);
    if (data == w->mpSendBuf) {
        return 6;
    }
    if (size > 0x200) {
        return 6;
    }
    if (size == 0) {
        return 6;
    }
    DC_StoreRange(data, size);
    r = WMi_SendCommand(0xf, 7, data, size, a, b, c, cb, arg);
    if (r == 0) {
        r = 2;
    }
    return r;
}

s32 WM_EndMP(s32 p0) {
    s32 t0 = WMi_GetSystemWork();
    s32 t1 = WMi_CheckStateEx(2, 9, 0xa);
    s32 v2 = t1;
    if (t1 == 0) {
        DC_InvalidateRange((void *)(*(u32 *)((u8 *)t0 + 0x4) + 0xc), 4);
        if (*(u32 *)((u8 *)*(u32 *)((u8 *)t0 + 0x4) + 0xc) == 0) {
            return 3;
        }
        WMi_SetCallbackTable(0x10, p0);
        s32 t3 = WMi_SendCommand(0x10, 0);
        s32 v4 = t3;
        if (t3 == 0) {
            v4 = 2;
        }
        v2 = v4;
    }
    return v2;
}

#pragma thumb reset

