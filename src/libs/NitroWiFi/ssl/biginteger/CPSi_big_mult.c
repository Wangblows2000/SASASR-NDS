#include <nitro/types.h>

s32 count_digits(const u16 *a, s32 n);
void CPSi_big_add_part(u16 *r, u32 v, s32 idx, s32 n);
void MI_CpuFill8(void *dst, u8 val, u32 n);

#pragma thumb on
void CPSi_big_mult(u16 *r, const u16 *a, const u16 *b, s32 n) {
    s32 la;
    s32 lb;
    s32 i;
    s32 j;
    i = 0;
    MI_CpuFill8(r, 0, n * 2);
    la = count_digits(a, n);
    lb = count_digits(b, n);
    for (; i < lb; i++) {
        for (j = 0; j < la && j < n - i; j++)
            CPSi_big_add_part(r, a[j] * b[i], i + j, n);
    }
}
#pragma thumb reset
