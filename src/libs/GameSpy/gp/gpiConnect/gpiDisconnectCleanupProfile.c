#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    void *f8;
    void *fc;
} B_020a6efc;

typedef struct {
    u8 pad0[8];
    void *f8;
    void *fc;
    void *f10;
    void *f14;
    u8 pad18[0x38 - 0x18];
    void *f38;
} C_020a6efc;

typedef struct {
    u8 pad0[8];
    B_020a6efc *b;
    C_020a6efc *c;
    s32 f10;
    void *f14;
    s32 f18;
    void *f1c;
} Item_020a6efc;

void gsifree(void *p);
void ArrayFree(void *q);
void gpiRemoveProfile(u8 **p, Item_020a6efc *it);

BOOL gpiDisconnectCleanupProfile(u8 **p, Item_020a6efc *it) {
    u8 *o = *p;
    if (it->b != 0 && *(s32 *)(o + 0x104) == 0) {
        gsifree(it->b->f8);
        it->b->f8 = 0;
        gsifree(it->b->fc);
        it->b->fc = 0;
        gsifree(it->b);
        it->b = 0;
    }
    if (it->c != 0 && *(s32 *)(o + 0x104) == 0) {
        gsifree(it->c->f8);
        it->c->f8 = 0;
        gsifree(it->c->fc);
        it->c->fc = 0;
        gsifree(it->c->f10);
        it->c->f10 = 0;
        gsifree(it->c->f14);
        it->c->f14 = 0;
        if (it->c->f38 != 0) {
            ArrayFree(it->c->f38);
            it->c->f38 = 0;
        }
        gsifree(it->c);
        it->c = 0;
    }
    gsifree(it->f14);
    it->f14 = 0;
    gsifree(it->f1c);
    it->f1c = 0;
    it->f18 = 0;
    if (it->f10 == 0 || (*(s32 *)(o + 0x104) == 1 && it->b == 0 && it->c == 0)) {
        gpiRemoveProfile(p, it);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
