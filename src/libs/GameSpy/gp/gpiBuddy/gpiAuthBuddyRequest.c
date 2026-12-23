#include <nitro/types.h>

#pragma thumb on

extern char data_021102dc[];
void gpiSetErrorString(void *p, const char *msg);

typedef struct {
    u32 a;
    u8 pad[0x10];
    void *buf;
    s32 ref;
} Item_020a5518;

BOOL gpiGetProfile(void *p, int a1, Item_020a5518 **out);
int gpiSendAuthBuddyRequest(void *p, Item_020a5518 *it);
void gsifree(void *buf);
BOOL gpiCanFreeProfile(Item_020a5518 *it);
void gpiRemoveProfile(void *p, Item_020a5518 *it);

int gpiAuthBuddyRequest(u8 **p, int a1) {
    u8 *o = *p;
    Item_020a5518 *it;
    int r;
    if (!gpiGetProfile(p, a1, &it)) {
        gpiSetErrorString(p, data_021102dc);
        return 2;
    }
    if (it->buf == 0) {
        gpiSetErrorString(p, data_021102dc);
        return 2;
    }
    r = gpiSendAuthBuddyRequest(p, it);
    if (r != 0)
        return r;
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
