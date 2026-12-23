#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[8];
    s32 *a;
    s32 *b;
} Item_020a5594;

BOOL gpiFixBuddyIndices(void *p, Item_020a5594 *it, s32 lim) {
    if (it->a != 0 && *it->a > lim)
        (*it->a)--;
    else if (it->b != 0 && *it->b > lim)
        (*it->b)--;
    return TRUE;
}

#pragma thumb reset
