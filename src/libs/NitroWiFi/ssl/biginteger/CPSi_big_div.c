#include <nitro/types.h>

#pragma thumb on

void MI_CpuFill8(void *dst, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void *memmove(void *dst, const void *src, u32 n);
s32 count_digits(const u16 *a, s32 n);
void CPSi_big_mult_small(u16 *r, const u16 *a, u32 m, s32 n);
s32 CPSi_big_compare(const u16 *a, const u16 *b, s32 n);
void CPSi_big_sub(u16 *r, const u16 *a, const u16 *b, s32 n);

void CPSi_big_div(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp) {
    s32 k;
    u64 d;
    s32 la;
    s32 lb;
    u16 *qq;
    u16 *rr;
    u32 qd;
    u64 num;
    qq = tmp + n;
    rr = qq + n;
    d = 0;
    MI_CpuFill8(qq, 0, n * 4);
    la = count_digits(a, n);
    lb = count_digits(b, n);
    if (la > 0 && lb > 0) {
        k = lb + (n - la) - 1;
        if (k >= n) {
            MI_CpuCopy8(a, rr, n << 1);
        } else {
            MI_CpuCopy8(a, qq + k, la * 2);
            if (lb > 2) {
                d = ((u64)b[lb - 1] << 32) + ((u64)b[lb - 2] << 16) + (u32)b[lb - 3];
            } else if (lb > 1) {
                d = ((u64)b[lb - 1] << 32) + ((u64)b[lb - 2] << 16);
            } else {
                d = (u64)b[lb - 1] << 32;
            }
            for (; k < n; k++) {
                memmove(qq + 1, qq, ((n << 1) - 1) * 2);
                num = ((u64)rr[lb] << 48) + ((u64)rr[lb - 1] << 32) + ((u64)rr[lb - 2] << 16) + (u32)rr[lb - 3];
                qd = num / d;
                if (qd > 0xffff) qd = 0xffff;
                for (;;) {
                    CPSi_big_mult_small(tmp, b, (u16)qd, n);
                    if (CPSi_big_compare(rr, tmp, n) >= 0) break;
                    qd--;
                }
                CPSi_big_sub(rr, rr, tmp, n);
                qq[0] = qd;
            }
        }
    }
    if (q) MI_CpuCopy8(qq, q, n << 1);
    if (r) MI_CpuCopy8(rr, r, n << 1);
}

#pragma thumb reset
