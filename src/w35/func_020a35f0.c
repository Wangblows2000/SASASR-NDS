#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[8];
    s32 *a;
    s32 *b;
} Item_020a35f0;

BOOL func_020a9d04(void *p, int a1, Item_020a35f0 **out);

BOOL func_020a35f0(u8 **p, int a1) {
    u8 *o;
    Item_020a35f0 *it;
    if (p == 0 || (o = *p) == 0)
        return FALSE;
    if (*(u32 *)(o + 0x108) != 0)
        return FALSE;
    if (func_020a9d04(p, a1, &it) && it->a != 0)
        return TRUE;
    if (func_020a9d04(p, a1, &it) && it->b != 0)
        return TRUE;
    return FALSE;
}

#pragma thumb reset
