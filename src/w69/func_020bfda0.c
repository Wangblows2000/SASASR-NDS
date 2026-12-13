#include <nitro/types.h>

#pragma thumb on

extern void *(*data_02121dec)(u32 size);
extern void (*data_02121e1c)(void *p);
void func_020d5174(void *dst, u32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 size);
s32 func_020bf884(const u16 *a, s32 n);
void func_020bfb28(u16 *r, const u16 *a, s32 n);
void func_020bfa74(u16 *r, const u16 *a, const u16 *b, s32 n);
void func_020bfbf0(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp);

void func_020bfda0(u16 *r, u16 *a, u16 *e, s32 n, u16 *m) {
    u16 *tmp;
    u16 *tmp2;
    u32 bytes;
    u32 nbits;
    s32 bit;
    tmp = data_02121dec(n * 8);
    if (tmp == 0) return;
    tmp2 = tmp + n;
    func_020d5174(r + 1, 0, (n - 1) * 2);
    r[0] = 1;
    bit = (n - func_020bf884(e, n)) * 16;
    nbits = n * 16;
    for (; bit < nbits; bit++) {
        if (e[n - (bit >> 4) - 1] & (0x8000U >> (bit & 0xf))) {
            func_020d5208(a, r, n * sizeof(u16));
            bit++;
            break;
        }
    }
    if (bit < nbits) {
        bytes = n * sizeof(u16);
        do {
            func_020bfb28(tmp, r, n);
            func_020d5208(tmp, r, bytes);
            if (m != 0) func_020bfbf0(0, r, m, r, n, tmp2);
            if ((0x8000U >> (bit & 0xf)) & e[n - (bit >> 4) - 1]) {
                func_020bfa74(tmp, r, a, n);
                func_020d5208(tmp, r, bytes);
                if (m != 0) func_020bfbf0(0, r, m, r, n, tmp2);
            }
            bit++;
        } while (bit < nbits);
    }
    data_02121e1c(tmp);
}

#pragma thumb reset
