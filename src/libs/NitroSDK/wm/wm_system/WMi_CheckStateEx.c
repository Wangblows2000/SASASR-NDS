#include <nitro/types.h>

typedef struct UnkSub_020de274 {
    u32 f0;
    u16 *state; /* 0x4 */
} UnkSub_020de274;

typedef struct UnkSys_020de274 {
    u16 f0;
    u16 pad;
    UnkSub_020de274 *sub;   /* 0x4 */
} UnkSys_020de274;

extern UnkSys_020de274 sSystem_wm_system;
s32 WMi_CheckInitialized(void);
void DC_InvalidateRange(void *p, u32 size);

#pragma thumb on

s32 WMi_CheckStateEx(u32 n, ...) {
    s32 ret = WMi_CheckInitialized();
    if (ret == 0) {
        u16 state;
        char *ap;
        DC_InvalidateRange(sSystem_wm_system.sub->state, 2);
        state = *sSystem_wm_system.sub->state;
        ret = 3;
        ap = (char *)(((u32)&n & ~3) + 4);
        while (n != 0) {
            if (*(u32 *)((ap += 4) - 4) == state) {
                ret = 0;
            }
            n--;
        }
    }
    return ret;
}

#pragma thumb reset
