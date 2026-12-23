#include <nitro/types.h>

typedef struct {
    u8 _0[0x14c];
    u32 f14c;
    u16 f150;
} UnkWork_020dee20;

typedef struct {
    u16 cmd;
    u16 *buf;
    u8 data[0x18];
    u32 f20;
    u16 f24;
    u16 f26;
} UnkReq_020dee20;

UnkWork_020dee20 *WMi_GetSystemWork(void);
s32 WMi_CheckStateEx(u32 n, ...);
void WMi_SetCallbackTable(u32 cmd, void *cb);
s32 WMi_SendCommandDirect(void *req, u32 size);
void DC_StoreRange(void *p, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void MI_CpuFill8(void *dst, u32 v, u32 size);

#pragma thumb on
s32 WM_StartConnectEx(void *cb, u16 *buf, void *data, u32 a, u16 b) {
    s32 r;
    UnkWork_020dee20 *w;
    UnkReq_020dee20 req;

    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    if (buf == NULL) {
        return 6;
    }
    DC_StoreRange(buf, *buf * 2);
    w = WMi_GetSystemWork();
    w->f150 = 0;
    w->f14c = 0;
    WMi_SetCallbackTable(0xc, cb);
    req.cmd = 0xc;
    req.buf = buf;
    if (data != NULL) {
        MI_CpuCopy8(data, req.data, 0x18);
    } else {
        MI_CpuFill8(req.data, 0, 0x18);
    }
    req.f20 = a;
    req.f26 = b;
    r = WMi_SendCommandDirect(&req, 0x28);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
