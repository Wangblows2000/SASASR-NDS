#include <nitro/types.h>

typedef struct UnkWork_020dea9c {
    u32 f00;    /* 0x00 */
    u32 f04;    /* 0x04 */
    u8 pad08[8];
    u32 f10;    /* 0x10 */
} UnkWork_020dea9c;

s32 WMi_CheckStateEx(u32 n, ...);
void WMi_SetCallbackTable(u32 idx, u32 v);
void WMi_InsertSleepCallback(void);
UnkWork_020dea9c *WMi_GetSystemWork(void);
s32 WMi_SendCommand(u16 cmd, u16 n, ...);

#pragma thumb on

s32 WMi_EnableEx(u32 cb, u32 arg) {
    s32 r = WMi_CheckStateEx(1, 0);
    if (r == 0) {
        UnkWork_020dea9c *w;
        WMi_SetCallbackTable(3, cb);
        WMi_InsertSleepCallback();
        w = WMi_GetSystemWork();
        r = WMi_SendCommand(3, 4, w->f00, w->f04, w->f10, arg);
        if (r == 0) {
            r = 2;
        }
    }
    return r;
}

#pragma thumb reset
