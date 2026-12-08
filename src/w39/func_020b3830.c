#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; u32 w; } Key_020b3830;
typedef struct { u32 a; s32 ref; } Ent_020b3830;

void *func_020b27f0(void *p);
Ent_020b3830 *func_0209b238(void *d, Key_020b3830 *k);
void func_0209b1f4(void *d, Key_020b3830 *k);

void func_020b3830(void *p, u32 key) {
    Key_020b3830 k;
    Ent_020b3830 *e;
    k.v = key;
    e = func_0209b238(func_020b27f0(p), &k);
    if (e != 0) {
        if (--e->ref == 0) {
            func_0209b1f4(func_020b27f0(p), &k);
        }
    }
}

#pragma thumb reset
