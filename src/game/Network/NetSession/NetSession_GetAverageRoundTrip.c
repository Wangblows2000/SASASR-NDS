#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_02042778_sub;

static inline BOOL isActive(u8 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return ((UnkStruct_02042778_sub **)(o + 8))[idx]->c1;
}

s32 NetSession_GetAverageRoundTrip(u8 *o)
{
    s32 sum = 0;
    s32 n = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (isActive(o, i)) {
            n++;
            sum += *(s32 *)(o + 0x2d8 + i * 0x50);
        }
    }
    if (n != 0) {
        return sum / n;
    }
    return 0;
}

#pragma thumb reset
