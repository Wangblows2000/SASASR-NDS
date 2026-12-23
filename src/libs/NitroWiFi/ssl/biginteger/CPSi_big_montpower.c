#include <nitro/types.h>

#pragma thumb on

extern void *(*CPSiAlloc)(u32 size);
extern void (*CPSiFree)(void *p);
void MI_CpuFill8(void *dst, u32 v, u32 n);
s32 count_digits(const u16 *a, s32 n);
void CPSi_big_modinv(u16 *out, u16 *a, u16 *m, s32 n, u16 *tmp);
void CPSi_big_mult(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_subsmall(u16 *r, const u16 *a, u16 v, s32 n);
void CPSi_big_div(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp);
void CPSi_big_montmult(u16 *r, u16 *t, u16 *b, s32 n, s32 len, u16 *m, u16 *mi, u16 *t1, u16 *t2);

void CPSi_big_montpower(u16 *out, u16 *a, u16 *e, s32 n, u16 *m) {
    u16 *buf;
    u16 *t1;
    u16 *t2;
    u16 *t3;
    u16 *t4;
    u16 *t5;
    u16 *t6;
    u32 bits;
    s32 len;
    s32 i;
    buf = CPSiAlloc(n * 0x16);
    if (buf == 0) return;
    i = 0;
    MI_CpuFill8(buf, 0, n * 0x16);
    t1 = buf + n;
    t2 = t1 + n;
    t3 = t2 + n;
    t4 = t3 + n;
    t5 = t4 + n;
    t6 = t5 + n;
    len = count_digits(m, n);
    buf[len] = 1;
    CPSi_big_modinv(t1, buf, m, n, t2);
    CPSi_big_mult(t3, buf, t1, n);
    CPSi_big_subsmall(t1, t3, 1, n);
    CPSi_big_div(t1, t1, m, 0, n, t6);
    CPSi_big_mult(t2, a, buf, n);
    CPSi_big_div(0, t2, m, t2, n, t6);
    CPSi_big_div(0, buf, m, out, n, t6);
    bits = len * 16;
    for (; i < bits; i++) {
        CPSi_big_montmult(out, t5, (u16 *)1, n, len, m, t1, t3, t4);
        if ((0x8000U >> (i & 0xf)) & e[len - (i >> 4) - 1]) {
            CPSi_big_montmult(out, t5, t2, n, len, m, t1, t3, t4);
        }
    }
    CPSi_big_montmult(out, t5, 0, n, len, m, t1, t3, t4);
    CPSiFree(buf);
}

#pragma thumb reset
