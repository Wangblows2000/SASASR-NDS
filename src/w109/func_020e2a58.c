#include <nitro/types.h>

typedef s32 (*UnkCmp_020e2a58)(const void *, const void *);

#pragma thumb on
static inline void Swap(u8 *a, u8 *b, u32 size) {
    u8 t;
    for (; size != 0; size--) {
        t = *a;
        *a++ = *b;
        *b++ = t;
    }
}

void func_020e2a58(void *base, u32 n, u32 size, UnkCmp_020e2a58 cmp) {
    u32 l;
    u8 *lp;
    u8 *rp;
    u32 i;
    u8 *p;
    u8 *q;

    if (n < 2) {
        return;
    }
    l = (n >> 1) + 1;
    lp = (u8 *)base + size * (l - 1);
    rp = (u8 *)base + size * (n - 1);
    for (;;) {
        if (l > 1) {
            l--;
            lp -= size;
        } else {
            Swap(lp, rp, size);
            if (--n == 1) {
                return;
            }
            rp -= size;
        }
        i = l;
        p = (u8 *)base + size * (i - 1);
        while (i * 2 <= n) {
            i *= 2;
            q = p;
            p = (u8 *)base + size * (i - 1);
            if (i < n && cmp(p, p + size) < 0) {
                i++;
                p += size;
            }
            if (cmp(q, p) >= 0) {
                break;
            }
            Swap(q, p, size);
        }
    }
}
#pragma thumb reset
