#include <nitro/types.h>

#pragma thumb on

extern char data_02110c04[];
extern char data_02110c18[];
void func_020abe88(void *p, const char *msg);
char *func_0209c140(const char *s);
void func_020a85dc(void);
void func_0209aed4(void *a, void *kv, void (*cb)(void));

typedef struct { char *k; char *v; } KV_020a85e8;

int func_020a85e8(void *p, void *a1, const char *k, const char *v) {
    KV_020a85e8 kv;
    if (k == 0) {
        func_020abe88(p, data_02110c04);
        return 2;
    }
    if (v == 0) {
        func_020abe88(p, data_02110c18);
        return 2;
    }
    kv.k = func_0209c140(k);
    kv.v = func_0209c140(v);
    func_0209aed4(a1, &kv, func_020a85dc);
    return 0;
}

#pragma thumb reset
