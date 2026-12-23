#include <nitro/types.h>

#pragma thumb on

void MI_CpuCopy8(const void *src, void *dst, u32 size);
s32 CPSi_big_sign(const u16 *a, s32 n);
void CPSi_big_mult(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_sub(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_add(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_div(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp);

void CPSi_big_modinv(u16 *out, u16 *a, u16 *m, s32 n, u16 *tmp) {
    u16 *t1;
    u16 *t2;
    u16 *t3;
    u16 *t4;
    u16 *t6;
    u16 *t5;
    s32 bytes;
    bytes = n * 2;
    t1 = tmp + n;
    t2 = t1 + n;
    t3 = t2 + n;
    t4 = t3 + n;
    t5 = t4 + n;
    t6 = t5 + n;
    MI_CpuCopy8(a, tmp, bytes);
    MI_CpuCopy8(m, t2, bytes);
    t3[0] = 1;
    while (CPSi_big_sign(tmp, n) > 0) {
        CPSi_big_div(t1, t2, tmp, t5, n, t6);
        MI_CpuCopy8(tmp, t2, bytes);
        MI_CpuCopy8(t5, tmp, bytes);
        CPSi_big_mult(t5, t1, t3, n);
        CPSi_big_sub(t5, t4, t5, n);
        MI_CpuCopy8(t3, t4, bytes);
        MI_CpuCopy8(t5, t3, bytes);
    }
    CPSi_big_add(t4, t4, m, n);
    CPSi_big_div(0, t4, m, out, n, t6);
}

#pragma thumb reset
