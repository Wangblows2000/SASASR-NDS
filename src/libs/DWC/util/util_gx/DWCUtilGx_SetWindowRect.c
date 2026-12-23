#include <nitro/types.h>

#pragma thumb on

static inline void SetWin(u32 reg, int x0, int y0, int x1, int y1) {
    *(vu16 *)reg = (u16)(((x0 << 8) & 0xff00) | (u8)x1);
    *(vu16 *)(reg + 4) = (u16)(((y0 << 8) & 0xff00) | (u8)y1);
}

void DWCUtilGx_SetWindowRect(s32 screen, s32 win, u16 *r) {
    if (screen == 1) {
        if (win == 0) {
            SetWin(0x04001040, r[0], r[1], r[2], r[3]);
        } else {
            SetWin(0x04001042, r[0], r[1], r[2], r[3]);
        }
    } else {
        if (win == 0) {
            SetWin(0x04000040, r[0], r[1], r[2], r[3]);
        } else {
            SetWin(0x04000042, r[0], r[1], r[2], r[3]);
        }
    }
}

#pragma thumb reset
