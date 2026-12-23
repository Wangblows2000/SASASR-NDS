#include <nitro/types.h>

s32 count_digits(const u16 *a, s32 n);
void MI_CpuFill8(void *dst, u8 val, u32 n);

#pragma thumb on
void CPSi_big_mult_small(u16 *r, const u16 *a, u32 m, s32 n) {
    s32 len;
    s32 i;
    u32 c;
    len = count_digits(a, n);
    c = 0;
    for (i = 0; i < len; i++) {
        c += a[i] * m;
        r[i] = c;
        c >>= 16;
    }
    if (i < n)
        r[i++] = c;
    MI_CpuFill8(&r[i], 0, (n - i) * 2);
}
#pragma thumb reset
