#include <nitro/types.h>

typedef struct {
    u16 cmd;
    u16 _2;
    u16 *recvBuf;     /* 0x04 */
    u32 recvSize;     /* 0x08 */
    u16 *sendBuf;     /* 0x0c */
    u32 sendSize;     /* 0x10 */
    u8 _14[0x1c];
    u8 tmp[0x10];     /* 0x30 */
} UnkReq_020def88;

typedef struct {
    u8 _0[0xc];
    u32 state;       /* 0x0c */
    u8 _10[0x9c - 0x10];
    u16 f9c;         /* 0x9c */
    u8 _9e[0xc6 - 0x9e];
    u16 fc6;         /* 0xc6 */
    u8 _c8[0x188 - 0xc8];
    u16 f188;        /* 0x188 */
} UnkWork_020def88;

typedef struct {
    u32 _0;
    UnkWork_020def88 *work;
} UnkCtx_020def88;

UnkCtx_020def88 *WMi_GetSystemWork(void);
s32 WMi_CheckStateEx(u32 n, u32 a, u32 b);
void DC_InvalidateRange(void *p, u32 size);
s32 WM_GetMPReceiveBufferSize(void);
s32 WM_GetMPSendBufferSize(void);
void WMi_SetCallbackTable(u32 cmd, void *cb);
void MIi_CpuClear32(u32 data, void *dst, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
s32 WMi_SendCommandDirect(void *req, u32 size);

#pragma thumb on
s32 WMi_StartMP(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, const void *tmp) {
    UnkWork_020def88 *w = WMi_GetSystemWork()->work;
    s32 r;
    s32 sz;
    UnkReq_020def88 req;

    r = WMi_CheckStateEx(2, 7, 8);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&w->f188, 2);
    DC_InvalidateRange(&w->fc6, 2);
    if (w->f188 != 0 && w->fc6 != 1) {
        return 3;
    }
    DC_InvalidateRange(&w->state, 4);
    if (w->state == 1) {
        return 3;
    }
    if (recvSize & 0x3f) {
        return 6;
    }
    sz = sendSize;
    if (sz & 0x1f) {
        return 6;
    }
    DC_InvalidateRange(&w->f9c, 2);
    if (w->f9c == 0) {
        if (recvSize < WM_GetMPReceiveBufferSize()) {
            return 6;
        }
        if (sz < WM_GetMPSendBufferSize()) {
            return 6;
        }
    }
    WMi_SetCallbackTable(0xe, cb);
    MIi_CpuClear32(0, &req, sizeof(req));
    req.cmd = 0xe;
    req.recvBuf = recvBuf;
    req.recvSize = (u32)recvSize >> 1;
    req.sendBuf = sendBuf;
    req.sendSize = sendSize;
    MIi_CpuClear32(0, req._14, sizeof(req._14));
    MIi_CpuCopy32(tmp, req.tmp, sizeof(req.tmp));
    r = WMi_SendCommandDirect(&req, sizeof(req));
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
