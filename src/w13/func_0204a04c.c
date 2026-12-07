#include <nitro/types.h>
#pragma thumb on
typedef struct {
    u8 pad[0xa4];
    void *fa4;
    u8 pada8[0x10];
    void *fb8;
    s32 fbc;
    u8 padc0[4];
    void *fc4;
} UnkEnt_0204a04c;
typedef struct { s32 n; s32 cap; void **data; } UnkArrA_0204a04c;
typedef struct { s32 n; s32 cap; UnkEnt_0204a04c **data; } UnkArrB_0204a04c;
typedef struct { UnkArrA_0204a04c a; UnkArrB_0204a04c b; s32 f18; } UnkStruct_0204a04c;
extern void *data_021145cc;
void func_020c61c8(void *);
void *func_02005b18(void *, void *, void *);
void *func_020c652c(void *);
void *func_020c6524(void *);
void func_020c5e68(void *, void *);
void func_02005c60(void *, void *, void *);
void func_0204a04c(UnkStruct_0204a04c *o) {
    void *h;
    UnkEnt_0204a04c *e;
    void *r;
    s32 i;
    if (o->f18 > 0) {
        func_020c61c8(o->a.data[0]);
        h = o->a.data[0];
        e = o->b.data[0];
        if (h == e->fc4) {
            r = func_02005b18(data_021145cc, e->fb8, e->fa4);
            h = func_020c652c(h);
            func_020c5e68(func_020c6524(r), h);
            func_02005c60(data_021145cc, e->fb8, e->fa4);
            e->fbc--;
        }
        o->b.n--;
        for (i = 0; i < o->b.n; i++) {
            o->b.data[i] = o->b.data[i + 1];
        }
        o->a.n--;
        for (i = 0; i < o->a.n; i++) {
            o->a.data[i] = o->a.data[i + 1];
        }
        o->f18--;
    }
}
#pragma thumb reset
