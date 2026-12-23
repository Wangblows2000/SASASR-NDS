#include <nitro/types.h>

#pragma thumb on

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
