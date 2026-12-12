#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;
    s32 f4;
    char name[0x100];
    char desc[0x100];
    s32 f208;
    s32 f20c;
    s32 f210;
} Info_020a3480;

typedef struct {
    u8 pad0[4];
    s32 f4;
    char *name;
    char *desc;
    s32 f10;
    u16 f14;
    u8 pad16[2];
    s32 f18;
} B_020a3480;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1c - 8];
    s32 f1c;
    u16 f20;
    u8 pad22[0x30 - 0x22];
    s32 f30;
} C_020a3480;

typedef struct {
    s32 f0;
    u8 pad4[4];
    B_020a3480 *b;
    C_020a3480 *c;
} E_020a3480;

extern char data_0210ffd8[];
extern char data_0210ffe8[];

void func_020abe88(void *p, const char *msg);
void func_020abc04(char *dst, const char *src, u32 n);
void func_020e12e0(void *dst, int c, u32 n);
E_020a3480 *func_020a9ee0(u8 **p, s32 idx);

int func_020a3480(u8 **p, s32 idx, Info_020a3480 *out) {
    u8 *o;
    E_020a3480 *e;
    s32 n;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0) {
        func_020e12e0(out, 0, sizeof(Info_020a3480));
        return 0;
    }
    if (out == 0) {
        func_020abe88(p, data_0210ffd8);
        return 2;
    }
    n = *(s32 *)(o + 0x5d0);
    if (idx < 0 || idx >= n) {
        func_020abe88(p, data_0210ffe8);
        return 2;
    }
    e = func_020a9ee0(p, idx);
    if (e == 0) {
        func_020abe88(p, data_0210ffe8);
        return 2;
    }
    if (e->c != 0 && e->c->f4 == 0) {
        out->f0 = e->f0;
        out->f4 = e->c->f4;
        out->name[0] = 0;
        out->desc[0] = 0;
        out->f208 = e->c->f1c;
        out->f20c = e->c->f20;
        out->f210 = e->c->f30;
    } else {
        out->f0 = e->f0;
        out->f4 = e->b->f4;
        if (e->b->name != 0)
            func_020abc04(out->name, e->b->name, 0x100);
        else
            out->name[0] = 0;
        if (e->b->desc != 0)
            func_020abc04(out->desc, e->b->desc, 0x100);
        else
            out->desc[0] = 0;
        out->f208 = e->b->f10;
        out->f20c = e->b->f14;
        out->f210 = e->b->f18;
    }
    return 0;
}

#pragma thumb reset
