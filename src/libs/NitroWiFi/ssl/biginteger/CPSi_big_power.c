#include <nitro/types.h>

#pragma thumb on

extern void *(*CPSiAlloc)(u32 size);
extern void (*CPSiFree)(void *p);
void MI_CpuFill8(void *dst, u32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
s32 count_digits(const u16 *a, s32 n);
void CPSi_big_sqr(u16 *r, const u16 *a, s32 n);
void CPSi_big_mult(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_div(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp);

void CPSi_big_power(u16 *r, u16 *a, u16 *e, s32 n, u16 *m) {
    u16 *tmp;
    u16 *tmp2;
    u32 bytes;
    u32 nbits;
    s32 bit;
    tmp = CPSiAlloc(n * 8);
    if (tmp == 0) return;
    tmp2 = tmp + n;
    MI_CpuFill8(r + 1, 0, (n - 1) * 2);
    r[0] = 1;
    bit = (n - count_digits(e, n)) * 16;
    nbits = n * 16;
    for (; bit < nbits; bit++) {
        if (e[n - (bit >> 4) - 1] & (0x8000U >> (bit & 0xf))) {
            MI_CpuCopy8(a, r, n * sizeof(u16));
            bit++;
            break;
        }
    }
    if (bit < nbits) {
        bytes = n * sizeof(u16);
        do {
            CPSi_big_sqr(tmp, r, n);
            MI_CpuCopy8(tmp, r, bytes);
            if (m != 0) CPSi_big_div(0, r, m, r, n, tmp2);
            if ((0x8000U >> (bit & 0xf)) & e[n - (bit >> 4) - 1]) {
                CPSi_big_mult(tmp, r, a, n);
                MI_CpuCopy8(tmp, r, bytes);
                if (m != 0) CPSi_big_div(0, r, m, r, n, tmp2);
            }
            bit++;
        } while (bit < nbits);
    }
    CPSiFree(tmp);
}

#pragma thumb reset
