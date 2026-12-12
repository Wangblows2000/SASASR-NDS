#include <nitro/types.h>
#include "w63/hctx.h"

#pragma thumb on

void *func_020758c0(u32 heap, u32 size);
void func_020758ec(u32 heap, void *p, u32 a);
void func_0208e44c(u32 seed);
u8 func_0208e45c(void);
void func_0209c44c(u8 *src, char *dst, s32 n, u32 mode);
s32 func_0208e42c(s32 n);

s32 func_0208e790(char *out, u8 *a, s32 alen, u8 *b, u32 blen) {
    u32 sum = 0;
    s32 total = blen + alen;
    u8 *p;
    s32 i;
    u32 v;

    p = func_020758c0(8, total + 4);
    if (p == 0) {
        return 2;
    }
    for (i = 0; i < alen; i++) {
        p[i + 4] = a[i];
    }
    for (i = 0; i < (s32)blen; i++) {
        (p + alen)[i + 4] = b[i];
    }
    for (i = 0; i < total; i++) {
        sum += p[i + 4];
    }
    func_0208e44c(sum);
    for (i = 0; i < total; i++) {
        p[i + 4] ^= func_0208e45c();
    }
    v = sum ^ data_0210e9e4.unk50;
    p[0] = v >> 24;
    p[1] = v >> 16;
    p[2] = v >> 8;
    p[3] = v;
    func_0209c44c(p, out, total + 4, 2);
    func_020758ec(8, p, 0);
    out[func_0208e42c(total + 4)] = 0;
    return 0;
}

#pragma thumb reset
