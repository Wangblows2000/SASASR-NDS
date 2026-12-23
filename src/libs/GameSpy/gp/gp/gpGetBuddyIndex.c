#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[8];
    s32 *a;
    s32 *b;
} Item_020a3588;

BOOL gpiGetProfile(void *p, int a1, Item_020a3588 **out);

int gpGetBuddyIndex(u8 **p, int a1, s32 *out) {
    u8 *o;
    Item_020a3588 *it;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0) {
        *out = 0;
        return 0;
    }
    if (gpiGetProfile(p, a1, &it) && it->a != 0)
        *out = *it->a;
    else if (gpiGetProfile(p, a1, &it) && it->b != 0)
        *out = *it->b;
    else
        *out = -1;
    return 0;
}

#pragma thumb reset
