#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff5c[];
void gpiSetErrorString(void *p, const char *msg);

typedef struct {
    u8 pad[0x14];
    void *buf;
    s32 ref;
} Item_020a33c8;

BOOL gpiGetProfile(void *p, int a1, Item_020a33c8 **out);
void gsifree(void *buf);
BOOL gpiCanFreeProfile(Item_020a33c8 *it);
void gpiRemoveProfile(void *p, Item_020a33c8 *it);

int gpDenyBuddyRequest(u8 **p, int a1) {
    u8 *o;
    Item_020a33c8 *it;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString(p, data_0210ff5c);
        return 2;
    }
    if (!gpiGetProfile(p, a1, &it))
        return 0;
    it->ref--;
    if (*(u32 *)(o + 0x100) == 0 && it->ref <= 0) {
        gsifree(it->buf);
        it->buf = 0;
        if (gpiCanFreeProfile(it))
            gpiRemoveProfile(p, it);
    }
    return 0;
}

#pragma thumb reset
