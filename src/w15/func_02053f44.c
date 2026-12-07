#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u32 key;
    s32 f14;
    s32 f18;
    s32 f1c;
} UnkEnt_02053f44;

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    u8 pad10[0x10];
    s32 f20;
} UnkHdr_02053f44;

BOOL func_02054040(void *t, UnkEnt_02053f44 *e);
void func_0206b450(s32 p);

s32 func_02053f44(void *t, UnkHdr_02053f44 *h) {
    UnkEnt_02053f44 *e = (UnkEnt_02053f44 *)((u8 *)&h->f8 + h->f8);
    s32 n;
    s32 i;
    h->f20 = (s32)((u8 *)&h->f20 + h->f20);
    h->f8 = (s32)e;
    n = 0;
    for (i = 0; i < h->fc; i++) {
        e->f14 = (s32)((u8 *)&e->f14 + e->f14);
        e->f1c = (s32)((u8 *)&e->f1c + e->f1c);
        e->f18 = (s32)((u8 *)&e->f18 + e->f18);
        e->f4 = 0;
        e->f8 = 0;
        e->fc = 0;
        e->f0 = 0;
        func_02054040(t, e);
        func_0206b450(e->f1c);
        e++;
        n++;
    }
    return n;
}

#pragma thumb reset
