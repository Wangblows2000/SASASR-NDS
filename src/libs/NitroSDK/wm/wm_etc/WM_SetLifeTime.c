#include <nitro/types.h>

s32 WMi_CheckIdle(void);
void WMi_SetCallbackTable(u32 cmd, void *cb);
s32 WMi_SendCommand(u32 cmd, u32 n, ...);

#pragma thumb on
s32 WM_SetLifeTime(void *cb, u32 a, u32 b, u32 c, u16 d) {
    s32 r;

    r = WMi_CheckIdle();
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0x1d, cb);
    r = WMi_SendCommand(0x1d, 4, a, b, c, d);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
