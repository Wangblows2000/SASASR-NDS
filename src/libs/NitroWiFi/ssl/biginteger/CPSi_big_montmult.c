#include <nitro/types.h>

void MI_CpuCopy8(const void *src, void *dst, u32 n);
void MI_CpuFill8(void *dst, u8 val, u32 n);
void memmove(void *dst, const void *src, s32 n);
void CPSi_big_sqr(u16 *r, const u16 *a, s32 n);
void CPSi_big_mult(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_add(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_sub(u16 *r, const u16 *a, const u16 *b, s32 n);
s32 CPSi_big_compare(const u16 *a, const u16 *b, s32 n);

#pragma thumb on
void CPSi_big_montmult(u16 *x, u16 *tmp, const u16 *b, s32 n, s32 k, const u16 *m, const u16 *mi,
                   u16 *t1, u16 *t2) {
    u32 rb;
    MI_CpuCopy8(x, tmp, n * sizeof(u16));
    if (b == (const u16 *)1)
        CPSi_big_sqr(x, tmp, n);
    else if (b != NULL)
        CPSi_big_mult(x, tmp, b, n);
    CPSi_big_mult(t1, x, mi, k);
    rb = (n - k) * sizeof(u16);
    MI_CpuFill8(t1 + k, 0, rb);
    CPSi_big_mult(t2, t1, m, n);
    CPSi_big_add(x, x, t2, n);
    memmove(x, x + k, rb);
    MI_CpuFill8(x + n - k, 0, k * sizeof(u16));
    switch (CPSi_big_compare(x, m, n)) {
    case 0:
        MI_CpuFill8(x, 0, n * sizeof(u16));
        break;
    case 1:
        CPSi_big_sub(x, x, m, n);
        break;
    }
}
#pragma thumb reset
