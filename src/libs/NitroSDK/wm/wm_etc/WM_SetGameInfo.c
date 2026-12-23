#include <nitro/types.h>

extern u8 sGameInfo_wm_etc[];

s32 WMi_CheckStateEx(u32 n, ...);
void WMi_SetCallbackTable(u32 cmd, void *cb);
s32 WMi_SendCommand(u32 cmd, u32 n, ...);
void DC_StoreRange(void *p, u32 size);
void MIi_CpuCopy16(const void *src, void *dst, u32 size);

#pragma thumb on
s32 WM_SetGameInfo(void *cb, const void *src, u32 len, u32 a, u16 b, u8 c) {
    s32 r;

    r = WMi_CheckStateEx(2, 7, 9);
    if (r != 0) {
        return r;
    }
    if (src == NULL) {
        return 6;
    }
    if (len > 0x70) {
        return 6;
    }
    MIi_CpuCopy16(src, sGameInfo_wm_etc, len);
    DC_StoreRange(sGameInfo_wm_etc, len);
    WMi_SetCallbackTable(0x18, cb);
    r = WMi_SendCommand(0x18, 5, sGameInfo_wm_etc, len, a, b, c);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
