#include <nitro/types.h>

typedef struct {
    u16 state;
    u8 _2[0x182 - 2];
    u16 f182;
} UnkWork_020deea4;

typedef struct {
    u32 _0;
    UnkWork_020deea4 *work;
} UnkCtx_020deea4;

UnkCtx_020deea4 *WMi_GetSystemWork(void);
s32 WMi_CheckStateEx(u32 n, ...);
void WMi_SetCallbackTable(u32 cmd, void *cb);
s32 WMi_SendCommand(u32 cmd, u32 n, ...);
void DC_InvalidateRange(void *p, u32 size);

#pragma thumb on
s32 WM_Disconnect(void *cb, u32 ch) {
    UnkCtx_020deea4 *c = WMi_GetSystemWork();
    s32 r;

    r = WMi_CheckStateEx(5, 7, 9, 8, 10, 11);
    if (r != 0) {
        return r;
    }
    if (c->work->state == 7 || c->work->state == 9) {
        if (ch < 1 || ch > 15) {
            return 6;
        }
        DC_InvalidateRange(&c->work->f182, 2);
        if (!(c->work->f182 & (1 << ch))) {
            return 7;
        }
    } else if (ch != 0) {
        return 6;
    }
    WMi_SetCallbackTable(0xd, cb);
    r = WMi_SendCommand(0xd, 1, 1 << ch);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
