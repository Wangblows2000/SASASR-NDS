#include <nitro/types.h>

#pragma thumb on

void func_020d5174(void *dst, s32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 size);
void *func_020e12ac(void *dst, const void *src, u32 n);
s32 func_020bf884(const u16 *a, s32 n);
void func_020bfadc(u16 *r, const u16 *a, u32 m, s32 n);
s32 func_020bfa2c(const u16 *a, const u16 *b, s32 n);
void func_020bf984(u16 *r, const u16 *a, const u16 *b, s32 n);

void func_020bfbf0(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp) {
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
    func_020d5174(qq, 0, n * 4);
    la = func_020bf884(a, n);
    lb = func_020bf884(b, n);
    if (la > 0 && lb > 0) {
        k = lb + (n - la) - 1;
        if (k >= n) {
            func_020d5208(a, rr, n << 1);
        } else {
            func_020d5208(a, qq + k, la * 2);
            if (lb > 2) {
                d = ((u64)b[lb - 1] << 32) + ((u64)b[lb - 2] << 16) + (u32)b[lb - 3];
            } else if (lb > 1) {
                d = ((u64)b[lb - 1] << 32) + ((u64)b[lb - 2] << 16);
            } else {
                d = (u64)b[lb - 1] << 32;
            }
            for (; k < n; k++) {
                func_020e12ac(qq + 1, qq, ((n << 1) - 1) * 2);
                num = ((u64)rr[lb] << 48) + ((u64)rr[lb - 1] << 32) + ((u64)rr[lb - 2] << 16) + (u32)rr[lb - 3];
                qd = num / d;
                if (qd > 0xffff) qd = 0xffff;
                for (;;) {
                    func_020bfadc(tmp, b, (u16)qd, n);
                    if (func_020bfa2c(rr, tmp, n) >= 0) break;
                    qd--;
                }
                func_020bf984(rr, rr, tmp, n);
                qq[0] = qd;
            }
        }
    }
    if (q) func_020d5208(qq, q, n << 1);
    if (r) func_020d5208(rr, r, n << 1);
}

#pragma thumb reset
