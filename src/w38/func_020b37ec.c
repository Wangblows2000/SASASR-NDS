#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *s;
    s32 refs;
} UnkEntry_020b37ec;

void *func_020b27f0(void *a);
UnkEntry_020b37ec *func_0209b238(void *h, UnkEntry_020b37ec *k);
void func_0209b1b0(void *h, UnkEntry_020b37ec *k);
char *func_0209c140(const char *s);

char *func_020b37ec(void *a, char *s) {
    UnkEntry_020b37ec k;
    UnkEntry_020b37ec *e;
    k.s = s;
    e = func_0209b238(func_020b27f0(a), &k);
    if (e != 0) {
        e->refs++;
        return e->s;
    }
    k.s = func_0209c140(s);
    k.refs = 1;
    func_0209b1b0(func_020b27f0(a), &k);
    return k.s;
}

#pragma thumb reset
