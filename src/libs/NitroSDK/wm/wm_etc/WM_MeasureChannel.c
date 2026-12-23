#include <nitro/types.h>

typedef struct {
    u16 cmd;
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} UnkReq_020dfda0;

void *WMi_GetSystemWork(void);
s32 WMi_CheckStateEx(u32 n, ...);
void WMi_SetCallbackTable(u32 cmd, void *cb);
s32 WMi_SendCommandDirect(void *req, u32 size);

#pragma thumb on
s32 WM_MeasureChannel(void *cb, u16 a, u16 b, u16 c, u16 d) {
    s32 r;
    UnkReq_020dfda0 req;

    WMi_GetSystemWork();
    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0x1e, cb);
    req.cmd = 0x1e;
    req.a = a;
    req.b = b;
    req.c = c;
    req.d = d;
    r = WMi_SendCommandDirect(&req, 10);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
