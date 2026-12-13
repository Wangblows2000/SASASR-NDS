#include <nitro/types.h>

#pragma thumb on

s32 func_020bf884(const u16 *a, s32 n);
void func_020bfa58(u16 *r, u32 v, s32 pos, s32 n);
void func_020d5174(void *dst, u32 v, u32 n);

void func_020bfb28(u16 *r, const u16 *a, s32 n) {
    s32 len;
    s32 i;
    s32 j;
    s32 k;
    u32 v;
    len = func_020bf884(a, n);
    k = len * 2;
    if (k < n) {
        func_020d5174(r + k, 0, (n - k) * 2);
    }
    for (i = 0; i < len; i++) {
        k = i * 2;
        if (k >= n) break;
        v = a[i] * a[i];
        r[k] = v;
        if (k == n - 1) break;
        r[k + 1] = v >> 16;
    }
    for (i = 0; i < len; i++) {
        for (j = i + 1; j < len && (k = i + j) < n; j++) {
            v = a[j] * a[i];
            if (v <= 0x7fff8000) {
                func_020bfa58(r, v << 1, k, n);
            } else {
                func_020bfa58(r, v, k, n);
                func_020bfa58(r, v, k, n);
            }
        }
    }
}

#pragma thumb reset
