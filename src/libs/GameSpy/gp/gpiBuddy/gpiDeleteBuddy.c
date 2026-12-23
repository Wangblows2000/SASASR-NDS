#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 id;
    u8 pad4[4];
    void *f8;
    void *fc;
} B_020a55bc;

typedef struct {
    s32 id;
    u8 pad4[4];
    void *f8;
    void *fc;
    void *f10;
    void *f14;
    u8 pad18[0x38 - 0x18];
    void *f38;
} C_020a55bc;

typedef struct {
    s32 id;
    u8 pad4[4];
    B_020a55bc *b;
    C_020a55bc *c;
} Item_020a55bc;

extern char data_021102dc[];
extern char data_0211031c[];
extern char data_0211016c[];
extern char data_02110328[];
extern char data_02110190[];

void gpiSetErrorString(void *p, const char *msg);
BOOL gpiGetProfile(u8 **p, u32 id, Item_020a55bc **out);
void gpiAppendStringToBuffer(void *p, void *buf, const char *s);
void gpiAppendIntToBuffer(void *p, void *buf, u32 v);
void gsifree(void *p);
BOOL gpiCanFreeProfile(Item_020a55bc *it);
void gpiRemoveProfile(u8 **p, Item_020a55bc *it);
BOOL gpiProfileMap(u8 **p, void *cb, s32 arg);
void ArrayFree(void *q);
void gpiFixBuddyIndices(void);

int gpiDeleteBuddy(u8 **p, u32 a1, s32 mode) {
    Item_020a55bc *it;
    u8 *o;
    s32 id;
    o = *p;
    if (!gpiGetProfile(p, a1, &it)) {
        gpiSetErrorString(p, data_021102dc);
        return 2;
    }
    if (mode == 1) {
        gpiAppendStringToBuffer(p, o + 0x210, data_0211031c);
        gpiAppendStringToBuffer(p, o + 0x210, data_0211016c);
        gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
        gpiAppendStringToBuffer(p, o + 0x210, data_02110328);
        gpiAppendIntToBuffer(p, o + 0x210, it->id);
        gpiAppendStringToBuffer(p, o + 0x210, data_02110190);
    }
    if (it->b != 0) {
        id = it->b->id;
        gsifree(it->b->f8);
        it->b->f8 = 0;
        gsifree(it->b->fc);
        it->b->fc = 0;
        gsifree(it->b);
        it->b = 0;
        if (gpiCanFreeProfile(it))
            gpiRemoveProfile(p, it);
        (*(s32 *)(o + 0x5d0))--;
        gpiProfileMap(p, gpiFixBuddyIndices, id);
    }
    if (it->c != 0) {
        id = it->c->id;
        gsifree(it->c->f8);
        it->c->f8 = 0;
        gsifree(it->c->fc);
        it->c->fc = 0;
        gsifree(it->c->f10);
        it->c->f10 = 0;
        gsifree(it->c->f14);
        it->c->f14 = 0;
        gsifree(it->c);
        it->c = 0;
        if (it->c->f38 != 0) {
            ArrayFree(it->c->f38);
            it->c->f38 = 0;
        }
        if (gpiCanFreeProfile(it))
            gpiRemoveProfile(p, it);
        (*(s32 *)(o + 0x5d0))--;
        gpiProfileMap(p, gpiFixBuddyIndices, id);
    }
    return 0;
}

#pragma thumb reset
