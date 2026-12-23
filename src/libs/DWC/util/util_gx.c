#include <nitro/types.h>
#include "libs/DWC/util/util_gx.h"

#pragma thumb on

static inline u32 GetPlanes_0208d33c(vu32 *reg) {
    return (*reg & 0x1f00) >> 8;
}

static inline void SetPlanes_0208d33c(vu32 *reg, u32 planes) {
    *reg = (*reg & 0xffffe0ff) | (planes << 8);
}

void DWCUtilGx_ShowPlanes(s32 screen, u32 planes) {
    if (screen == 1) {
        SetPlanes_0208d33c((vu32 *)0x04001000, planes | GetPlanes_0208d33c((vu32 *)0x04001000));
    } else {
        SetPlanes_0208d33c((vu32 *)0x04000000, planes | GetPlanes_0208d33c((vu32 *)0x04000000));
    }
}

static inline u32 GetPlanes_0208d388(vu32 *reg) {
    return (*reg & 0x1f00) >> 8;
}

static inline void SetPlanes_0208d388(vu32 *reg, u32 planes) {
    *reg = (*reg & 0xffffe0ff) | (planes << 8);
}

void DWCUtilGx_HidePlanes(s32 screen, u32 planes) {
    if (screen == 1) {
        SetPlanes_0208d388((vu32 *)0x04001000, ~planes & GetPlanes_0208d388((vu32 *)0x04001000));
    } else {
        SetPlanes_0208d388((vu32 *)0x04000000, ~planes & GetPlanes_0208d388((vu32 *)0x04000000));
    }
}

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

static inline void SET_LO(u32 reg, u32 plane, BOOL eff) {
    u32 v = (*(vu16 *)reg & ~0x3f) | plane;
    if (eff) {
        v |= 0x20;
    }
    *(vu16 *)reg = (u16)v;
}

static inline void SET_HI(u32 reg, u32 plane, BOOL eff) {
    u32 v = (*(vu16 *)reg & ~0x3f00) | (plane << 8);
    if (eff) {
        v |= 0x2000;
    }
    *(vu16 *)reg = (u16)v;
}

void DWCUtilGx_SetWindowPlanes(s32 screen, s32 which, u32 plane, BOOL eff) {
    switch (which) {
    case 0:
        if (screen == 1) {
            SET_LO(0x04001048, plane, eff);
        } else {
            SET_LO(0x04000048, plane, eff);
        }
        break;
    case 1:
        if (screen == 1) {
            SET_HI(0x04001048, plane, eff);
        } else {
            SET_HI(0x04000048, plane, eff);
        }
        break;
    case 2:
        if (screen == 1) {
            SET_HI(0x0400104a, plane, eff);
        } else {
            SET_HI(0x0400004a, plane, eff);
        }
        break;
    case 3:
        if (screen == 1) {
            SET_LO(0x0400104a, plane, eff);
        } else {
            SET_LO(0x0400004a, plane, eff);
        }
        break;
    }
}

#pragma thumb reset

