#include <nitro/types.h>
#include "libs/NitroWiFi/ssl/biginteger.h"
#include "libs/MSL/common/mem.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroWiFi/CPS/network.h"

#pragma thumb on

s32 count_digits(const u16 *a, s32 n) {
    while (n != 0 && a[n - 1] == 0) {
        n--;
    }
    return n;
}

s32 CPSi_big_sign(s32 p0, s32 p1) {
    if ((0x8000 & *(u16 *)((u8 *)p0 + ((s32)((u8 *)p1 + -0x1) << 1))) != 0) {
        return -1;
    }
    s32 t0 = count_digits((const u16 *)p0, p1);
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

void CPSi_big_add(u16 *r, const u16 *a, const u16 *b, s32 n) {
    s32 len;
    s32 l2;
    s32 i;
    u32 carry;
    u32 v;
    len = count_digits(a, n);
    l2 = count_digits(b, n);
    if (len < l2)
        len = l2;
    if (len != n)
        len++;
    carry = 0;
    for (i = 0; i < len; i++) {
        v = a[i] + b[i] + carry;
        r[i] = v;
        carry = v >> 16;
    }
    if (r != a && r != b)
        MI_CpuFill8(&r[i], 0, (n - i) * 2);
}

void CPSi_big_add_small(u16 *r, const u16 *a, u32 c, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        c += a[i];
        r[i] = c;
        c >>= 16;
        if (c == 0)
            break;
    }
    if (r != a) {
        for (i++; i < n; i++)
            r[i] = a[i];
    }
}

void CPSi_big_negate(u16 *a, s32 n) {
    s32 i;
    for (i = 0; i < n; i++)
        a[i] = ~a[i];
    CPSi_big_add_small(a, a, 1, n);
}

void CPSi_big_sub(u16 *r, const u16 *a, const u16 *b, s32 n) {
    s32 len;
    s32 l2;
    s32 i;
    s32 borrow;
    s32 v;
    len = count_digits(a, n);
    l2 = count_digits(b, n);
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
        MI_CpuFill8(&r[i], 0, (n - i) * 2);
}

void CPSi_big_subsmall(u16 *r, const u16 *a, u32 c, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        c = a[i] - c;
        r[i] = c;
        c = (c >> 16) & 1;
        if (c == 0)
            break;
    }
    if (r != a) {
        for (i++; i < n; i++)
            r[i] = a[i];
    }
}

s32 CPSi_big_compare(const u16 *a, const u16 *b, s32 n) {
    s32 i;
    for (i = n - 1; i >= 0; i--) {
        if (a[i] > b[i])
            return 1;
        if (a[i] < b[i])
            return -1;
    }
    return 0;
}

void CPSi_big_add_part(u16 *a, u32 carry, s32 i, s32 n) {
    while (carry != 0 && i < n) {
        carry += a[i];
        a[i++] = carry;
        carry >>= 16;
    }
}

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

void CPSi_big_sqr(u16 *r, const u16 *a, s32 n) {
    s32 len;
    s32 i;
    s32 j;
    s32 k;
    u32 v;
    len = count_digits(a, n);
    k = len * 2;
    if (k < n) {
        MI_CpuFill8(r + k, 0, (n - k) * 2);
    }
    for (i = 0; i < len; i++) {
        k = i * 2;
        if (k >= n) break;
        v = a[i] * a[i];
        r[k] = v;
        if (k == n - 1) break;
        r[k + 1] = v >> 16;
    }
    for (i = 0; i < len; i++) {
        for (j = i + 1; j < len && (k = i + j) < n; j++) {
            v = a[j] * a[i];
            if (v <= 0x7fff8000) {
                CPSi_big_add_part(r, v << 1, k, n);
            } else {
                CPSi_big_add_part(r, v, k, n);
                CPSi_big_add_part(r, v, k, n);
            }
        }
    }
}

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
    while (CPSi_big_sign((s32)tmp, n) > 0) {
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

void CPSi_big_from_char(u16 *r, const u8 *in, s32 len, s32 n) {
    MI_CpuFill8(r, 0, n * 2);
    in += len - 1;
    for (; len > 1; len -= 2) {
        *r++ = *in + (in[-1] << 8);
        in -= 2;
    }
    if (len > 0)
        *r = *in;
}

void CPSi_char_from_big(u8 *out, const u16 *a, s32 len) {
    out += len - 1;
    while (len > 1) {
        *out-- = *a;
        *out-- = *(volatile const u16 *)a >> 8;
        a++;
        len -= 2;
    }
    if (len > 0)
        *out = *a;
}
#pragma thumb reset

