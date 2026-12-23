#include <nitro/types.h>

typedef struct {
    u8 _0[0x10];
    u32 f10;
} UnkWork_020df2b4;

typedef struct {
    u32 _0;
    UnkWork_020df2b4 *work;
} UnkCtx_020df2b4;

UnkCtx_020df2b4 *WMi_GetSystemWork(void);
s32 WMi_CheckStateEx(u32 n, ...);
void WMi_SetCallbackTable(u32 cmd, void *cb);
s32 WMi_SendCommand(u32 cmd, u32 n, ...);
void DC_InvalidateRange(void *p, u32 size);
void DC_StoreRange(void *p, u32 size);

#pragma thumb on
s32 WM_StartDCF(void *cb, void *buf, u32 size) {
    UnkCtx_020df2b4 *c = WMi_GetSystemWork();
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
    WMi_SetCallbackTable(0x11, cb);
    r = WMi_SendCommand(0x11, 2, buf, size);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
