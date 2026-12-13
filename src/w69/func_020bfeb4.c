#include <nitro/types.h>

#pragma thumb on

void func_020d5208(const void *src, void *dst, u32 size);
s32 func_020bf89c(const u16 *a, s32 n);
void func_020bfa74(u16 *r, const u16 *a, const u16 *b, s32 n);
void func_020bf984(u16 *r, const u16 *a, const u16 *b, s32 n);
void func_020bf8c4(u16 *r, const u16 *a, const u16 *b, s32 n);
void func_020bfbf0(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp);

void func_020bfeb4(u16 *out, u16 *a, u16 *m, s32 n, u16 *tmp) {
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
    func_020d5208(a, tmp, bytes);
    func_020d5208(m, t2, bytes);
    t3[0] = 1;
    while (func_020bf89c(tmp, n) > 0) {
        func_020bfbf0(t1, t2, tmp, t5, n, t6);
        func_020d5208(tmp, t2, bytes);
        func_020d5208(t5, tmp, bytes);
        func_020bfa74(t5, t1, t3, n);
        func_020bf984(t5, t4, t5, n);
        func_020d5208(t3, t4, bytes);
        func_020d5208(t5, t3, bytes);
    }
    func_020bf8c4(t4, t4, m, n);
    func_020bfbf0(0, t4, m, out, n, t6);
}

#pragma thumb reset
