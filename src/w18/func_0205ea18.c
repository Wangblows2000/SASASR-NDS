#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 a;
    s32 b;
} UnkPair_0205ea18;

typedef struct {
    u32 f0;
    void *f4;
    u32 f8;
    u8 padc[0x10 - 0xc];
    u32 f10;
    u32 f14;
    UnkPair_0205ea18 f18[6];
    u32 f48;
    u8 f4c[0x7c - 0x4c];
    u8 f7c;
} UnkSub_0205ea18;

typedef struct {
    void *vtbl;
    u8 pad4[0xc - 4];
    UnkSub_0205ea18 sub;
} UnkStruct_0205ea18;

extern u8 data_0210a580[];
extern u8 data_0210a588[];

void func_0200531c(void *p);
void *func_020567ac(u32 size, u32 a, u32 b);
void *func_02058d10(void *o, void *a);
void func_0205eae4(UnkStruct_0205ea18 *p);

UnkStruct_0205ea18 *func_0205ea18(UnkStruct_0205ea18 *p) {
    UnkSub_0205ea18 *q;
    void *o;
    s32 i;
    p->vtbl = data_0210a580;
    q = &p->sub;
    func_0200531c(q->f4c);
    p->sub.f0 = 0;
    o = func_020567ac(0x60, 1, 0);
    if (o != NULL) {
        o = func_02058d10(o, data_0210a588);
    }
    q->f4 = o;
    q->f8 = 0;
    q->f10 = 0;
    q->f14 = 0;
    for (i = 0; i < 6; i++) {
        q->f18[i].b = -1;
    }
    q->f48 = 0;
    q->f7c = 0;
    func_0205eae4(p);
    return p;
}

#pragma thumb reset
