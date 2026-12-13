#include <nitro/types.h>

void func_020d5208(const void *src, void *dst, u32 n);
void func_020d5174(void *dst, u8 val, u32 n);
void func_020e12ac(void *dst, const void *src, s32 n);
void func_020bfb28(u16 *r, const u16 *a, s32 n);
void func_020bfa74(u16 *r, const u16 *a, const u16 *b, s32 n);
void func_020bf8c4(u16 *r, const u16 *a, const u16 *b, s32 n);
void func_020bf984(u16 *r, const u16 *a, const u16 *b, s32 n);
s32 func_020bfa2c(const u16 *a, const u16 *b, s32 n);

#pragma thumb on
void func_020bff80(u16 *x, u16 *tmp, const u16 *b, s32 n, s32 k, const u16 *m, const u16 *mi,
                   u16 *t1, u16 *t2) {
    u32 rb;
    func_020d5208(x, tmp, n * sizeof(u16));
    if (b == (const u16 *)1)
        func_020bfb28(x, tmp, n);
    else if (b != NULL)
        func_020bfa74(x, tmp, b, n);
    func_020bfa74(t1, x, mi, k);
    rb = (n - k) * sizeof(u16);
    func_020d5174(t1 + k, 0, rb);
    func_020bfa74(t2, t1, m, n);
    func_020bf8c4(x, x, t2, n);
    func_020e12ac(x, x + k, rb);
    func_020d5174(x + n - k, 0, k * sizeof(u16));
    switch (func_020bfa2c(x, m, n)) {
    case 0:
        func_020d5174(x, 0, n * sizeof(u16));
        break;
    case 1:
        func_020bf984(x, x, m, n);
        break;
    }
}
#pragma thumb reset
