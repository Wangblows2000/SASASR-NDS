#include <nitro/types.h>
#pragma thumb on
void *func_020758cc(void *a, u32 size, u32 c);
u32 func_020758a8(void *p);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020758ec(void *a, void *p, u32 n);
void *func_02075920(void *a, void *src, u32 len, u32 n, u32 c) {
    void *r = func_020758cc(a, n, c);
    if (r == NULL) return NULL;
    if (src != NULL) {
        len = func_020758a8(src);
        if (len <= n) n = len;
        func_020d5208(src, r, n);
        func_020758ec(a, src, len);
    }
    return r;
}
#pragma thumb reset
