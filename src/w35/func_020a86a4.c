#include <nitro/types.h>

#pragma thumb on

extern char data_02110c04[];
void func_020abe88(void *p, const char *msg);
char *func_0209c140(const char *s);
void func_0209c69c(void *buf);
void func_020a85dc(void);

typedef struct { char *k; char *v; } KV_020a86a4;

s32 func_0209af80(void *dict, KV_020a86a4 *kv, void (*cb)(void), int a, int b);
KV_020a86a4 *func_0209ae60(void *dict, s32 idx);

int func_020a86a4(void *p, void *dict, const char *key, char **out) {
    KV_020a86a4 kv;
    KV_020a86a4 *e;
    s32 idx;
    if (key == 0) {
        func_020abe88(p, data_02110c04);
        return 2;
    }
    kv.k = func_0209c140(key);
    idx = func_0209af80(dict, &kv, func_020a85dc, 0, 1);
    if (idx != -1) {
        e = func_0209ae60(dict, idx);
        *out = e->v;
    }
    func_0209c69c(kv.k);
    kv.k = 0;
    return 0;
}

#pragma thumb reset
