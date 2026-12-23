#include <nitro/types.h>

#pragma thumb on

extern char data_02110c04[];
extern char data_02110c18[];
void gpiSetErrorString(void *p, const char *msg);
char *goastrdup(const char *s);
void gpiStatusInfoKeyCompFunc(void);
void ArrayInsertSorted(void *a, void *kv, void (*cb)(void));

typedef struct { char *k; char *v; } KV_020a85e8;

int gpiStatusInfoAddKey(void *p, void *a1, const char *k, const char *v) {
    KV_020a85e8 kv;
    if (k == 0) {
        gpiSetErrorString(p, data_02110c04);
        return 2;
    }
    if (v == 0) {
        gpiSetErrorString(p, data_02110c18);
        return 2;
    }
    kv.k = goastrdup(k);
    kv.v = goastrdup(v);
    ArrayInsertSorted(a1, &kv, gpiStatusInfoKeyCompFunc);
    return 0;
}

#pragma thumb reset
