#include <nitro/types.h>

#pragma thumb on

extern char data_02110c04[];
void gpiSetErrorString(void *p, const char *msg);
char *goastrdup(const char *s);
void gsifree(void *buf);
void gpiStatusInfoKeyCompFunc(void);

typedef struct { char *k; char *v; } KV_020a863c;

s32 ArraySearch(void *dict, KV_020a863c *kv, void (*cb)(void), int a, int b);
KV_020a863c *ArrayNth(void *dict, s32 idx);

int gpiStatusInfoSetKey(void *p, void *dict, const char *key, const char *val) {
    KV_020a863c kv;
    KV_020a863c *e;
    s32 idx;
    if (key == 0) {
        gpiSetErrorString(p, data_02110c04);
        return 2;
    }
    kv.k = goastrdup(key);
    idx = ArraySearch(dict, &kv, gpiStatusInfoKeyCompFunc, 0, 1);
    if (idx != -1) {
        e = ArrayNth(dict, idx);
        gsifree(e->v);
        e->v = goastrdup(val);
    }
    gsifree(kv.k);
    kv.k = 0;
    return 0;
}

#pragma thumb reset
