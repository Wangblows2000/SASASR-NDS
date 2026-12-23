#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

s32 MBi_SetMPData(u32 a, u32 b, u16 c, u16 d, u16 e);
void MBi_ChildCallback(void *arg);

s32 MBi_SendMP(u32 a, u32 b_, u32 c_) {
    u16 b = b_;
    u16 c = c_;
    s32 r;
    if (*(u16 *)(sWork_mb_wm.work + 0x528) == 0 || *(u16 *)(sWork_mb_wm.work + 0x526) == 1) {
        return 1;
    }
    switch (*(u16 *)(sWork_mb_wm.work + 0x524)) {
    case 1:
        r = MBi_SetMPData(*(u32 *)(sWork_mb_wm.work + 0x508), a, b,
                          *(u16 *)(sWork_mb_wm.work + 0x52c) == 0 ? 1000 : 0, c);
        if (r == 2) {
            sWork_mb_wm.work[0x50c] = 1;
        }
        if (r == 2) {
            return 0;
        }
        return r;
    case 2:
        r = MBi_SetMPData((u32)MBi_ChildCallback, a, b, 0, c);
        if (r == 2) {
            sWork_mb_wm.work[0x50c] = 1;
        }
        if (r == 2) {
            return 0;
        }
        return r;
    }
    return 1;
}

#pragma thumb reset
