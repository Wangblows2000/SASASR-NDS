#include <nitro/types.h>

typedef struct {
    u8 _0[0x14c];
    u32 f14c;
    u16 f150;
} UnkWork_020decb0;

UnkWork_020decb0 *WMi_GetSystemWork(void);
s32 WMi_CheckStateEx(u32 n, u32 a);
void WMi_SetCallbackTable(u32 cmd, void *cb);
s32 WMi_SendCommand(u32 cmd, u32 n, ...);

#pragma thumb on
s32 WMi_StartParentEx(void *cb, u32 arg) {
    s32 r;
    UnkWork_020decb0 *w;

    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    w = WMi_GetSystemWork();
    w->f150 = 0;
    w->f14c = 0;
    WMi_SetCallbackTable(8, cb);
    r = WMi_SendCommand(8, 1, arg);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
