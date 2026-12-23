#include <nitro/types.h>

#pragma thumb on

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

#pragma thumb reset
