#include <nitro/types.h>

s32 func_020bf884(const u16 *a, s32 n);
void func_020d5174(void *dst, u8 val, u32 n);

#pragma thumb on
void func_020bfadc(u16 *r, const u16 *a, u32 m, s32 n) {
    s32 len;
    s32 i;
    u32 c;
    len = func_020bf884(a, n);
    c = 0;
    for (i = 0; i < len; i++) {
        c += a[i] * m;
        r[i] = c;
        c >>= 16;
    }
    if (i < n)
        r[i++] = c;
    func_020d5174(&r[i], 0, (n - i) * 2);
}
#pragma thumb reset
