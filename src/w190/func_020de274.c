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

extern UnkSys_020de274 data_0212b748;
s32 func_020de234(void);
void func_020d74f4(void *p, u32 size);

#pragma thumb on

s32 func_020de274(u32 n, ...) {
    s32 ret = func_020de234();
    if (ret == 0) {
        u16 state;
        char *ap;
        func_020d74f4(data_0212b748.sub->state, 2);
        state = *data_0212b748.sub->state;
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
