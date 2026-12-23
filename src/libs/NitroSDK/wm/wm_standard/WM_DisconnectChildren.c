#include <nitro/types.h>

typedef struct {
    u16 state;
    u8 _2[0x182 - 2];
    u16 f182;
} UnkWork_020def2c;

typedef struct {
    u32 _0;
    UnkWork_020def2c *work;
} UnkCtx_020def2c;

UnkCtx_020def2c *WMi_GetSystemWork(void);
s32 WMi_CheckStateEx(u32 n, ...);
void WMi_SetCallbackTable(u32 cmd, void *cb);
s32 WMi_SendCommand(u32 cmd, u32 n, ...);
void DC_InvalidateRange(void *p, u32 size);

#pragma thumb on
s32 WM_DisconnectChildren(void *cb, u16 mask) {
    UnkCtx_020def2c *c = WMi_GetSystemWork();
    s32 r;

    r = WMi_CheckStateEx(2, 7, 9);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&c->work->f182, 2);
    if (!((c->work->f182 & mask) & 0xfffe)) {
        return 7;
    }
    WMi_SetCallbackTable(0xd, cb);
    r = WMi_SendCommand(0xd, 1, mask);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
