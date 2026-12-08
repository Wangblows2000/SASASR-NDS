#include <nitro/types.h>

s32 func_020bf884(const u16 *a, s32 n);
void func_020d5174(void *dst, u8 val, u32 n);

#pragma thumb on
void func_020bf984(u16 *r, const u16 *a, const u16 *b, s32 n) {
    s32 len;
    s32 l2;
    s32 i;
    s32 borrow;
    s32 v;
    len = func_020bf884(a, n);
    l2 = func_020bf884(b, n);
    if (len < l2)
        len = l2;
    if (len != n)
        len++;
    borrow = 0;
    for (i = 0; i < len || (i < n && borrow != 0); i++) {
        v = a[i] - b[i] + borrow;
        r[i] = v;
        borrow = v >> 16;
    }
    if (r != a && r != b)
        func_020d5174(&r[i], 0, (n - i) * 2);
}
#pragma thumb reset
