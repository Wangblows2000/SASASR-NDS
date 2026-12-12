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

void func_020abe88(void *p, const char *msg);
BOOL func_020a9d04(u8 **p, u32 id, Item_020a55bc **out);
void func_020a57e0(void *p, void *buf, const char *s);
void func_020a57fc(void *p, void *buf, u32 v);
void func_0209c69c(void *p);
BOOL func_020a9f54(Item_020a55bc *it);
void func_020a9dfc(u8 **p, Item_020a55bc *it);
BOOL func_020a9e84(u8 **p, void *cb, s32 arg);
void func_0209ae30(void *q);
void func_020a5594(void);

int func_020a55bc(u8 **p, u32 a1, s32 mode) {
    Item_020a55bc *it;
    u8 *o;
    s32 id;
    o = *p;
    if (!func_020a9d04(p, a1, &it)) {
        func_020abe88(p, data_021102dc);
        return 2;
    }
    if (mode == 1) {
        func_020a57e0(p, o + 0x210, data_0211031c);
        func_020a57e0(p, o + 0x210, data_0211016c);
        func_020a57fc(p, o + 0x210, *(u32 *)(o + 0x198));
        func_020a57e0(p, o + 0x210, data_02110328);
        func_020a57fc(p, o + 0x210, it->id);
        func_020a57e0(p, o + 0x210, data_02110190);
    }
    if (it->b != 0) {
        id = it->b->id;
        func_0209c69c(it->b->f8);
        it->b->f8 = 0;
        func_0209c69c(it->b->fc);
        it->b->fc = 0;
        func_0209c69c(it->b);
        it->b = 0;
        if (func_020a9f54(it))
            func_020a9dfc(p, it);
        (*(s32 *)(o + 0x5d0))--;
        func_020a9e84(p, func_020a5594, id);
    }
    if (it->c != 0) {
        id = it->c->id;
        func_0209c69c(it->c->f8);
        it->c->f8 = 0;
        func_0209c69c(it->c->fc);
        it->c->fc = 0;
        func_0209c69c(it->c->f10);
        it->c->f10 = 0;
        func_0209c69c(it->c->f14);
        it->c->f14 = 0;
        func_0209c69c(it->c);
        it->c = 0;
        if (it->c->f38 != 0) {
            func_0209ae30(it->c->f38);
            it->c->f38 = 0;
        }
        if (func_020a9f54(it))
            func_020a9dfc(p, it);
        (*(s32 *)(o + 0x5d0))--;
        func_020a9e84(p, func_020a5594, id);
    }
    return 0;
}

#pragma thumb reset
