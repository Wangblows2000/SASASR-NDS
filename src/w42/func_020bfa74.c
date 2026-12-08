#include <nitro/types.h>

s32 func_020bf884(const u16 *a, s32 n);
void func_020bfa58(u16 *r, u32 v, s32 idx, s32 n);
void func_020d5174(void *dst, u8 val, u32 n);

#pragma thumb on
void func_020bfa74(u16 *r, const u16 *a, const u16 *b, s32 n) {
    s32 la;
    s32 lb;
    s32 i;
    s32 j;
    i = 0;
    func_020d5174(r, 0, n * 2);
    la = func_020bf884(a, n);
    lb = func_020bf884(b, n);
    for (; i < lb; i++) {
        for (j = 0; j < la && j < n - i; j++)
            func_020bfa58(r, a[j] * b[i], i + j, n);
    }
}
#pragma thumb reset
