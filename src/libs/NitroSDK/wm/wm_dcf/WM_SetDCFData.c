#include <nitro/types.h>

typedef struct {
    u8 _0[0x10];
    u32 f10;
} UnkWork_020df31c;

typedef struct {
    u32 _0;
    UnkWork_020df31c *work;
} UnkCtx_020df31c;

UnkCtx_020df31c *WMi_GetSystemWork(void);
s32 WMi_CheckStateEx(u32 n, ...);
void WMi_SetCallbackTable(u32 cmd, void *cb);
s32 WMi_SendCommand(u32 cmd, u32 n, ...);
void DC_InvalidateRange(void *p, u32 size);
void DC_StoreRange(void *p, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

#pragma thumb on
s32 WM_SetDCFData(void *cb, const u8 *mac, void *buf, u32 size) {
    UnkCtx_020df31c *c = WMi_GetSystemWork();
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
    WMi_SetCallbackTable(0x12, cb);
    MI_CpuCopy8(mac, m, 6);
    r = WMi_SendCommand(0x12, 4, m[0], m[1], buf, size);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
