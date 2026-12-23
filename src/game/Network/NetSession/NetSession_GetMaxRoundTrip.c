#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_020427c0_sub;

static inline BOOL isActive(u8 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return ((UnkStruct_020427c0_sub **)(o + 8))[idx]->c1;
}

s32 NetSession_GetMaxRoundTrip(u8 *o)
{
    s32 max = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (isActive(o, i)) {
            s32 v = *(s32 *)(o + 0x2d8 + i * 0x50);
            if (v > max) {
                max = v;
            }
        }
    }
    return max;
}

#pragma thumb reset
