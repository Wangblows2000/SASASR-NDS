#include <nitro/types.h>

#pragma thumb on

extern void *(*data_02121dec)(u32 size);
extern void (*data_02121e1c)(void *p);
void func_020d5174(void *dst, u32 v, u32 n);
s32 func_020bf884(const u16 *a, s32 n);
void func_020bfeb4(u16 *out, u16 *a, u16 *m, s32 n, u16 *tmp);
void func_020bfa74(u16 *r, const u16 *a, const u16 *b, s32 n);
void func_020bf9f4(u16 *r, const u16 *a, u16 v, s32 n);
void func_020bfbf0(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp);
void func_020bff80(u16 *r, u16 *t, u16 *b, s32 n, s32 len, u16 *m, u16 *mi, u16 *t1, u16 *t2);

void func_020c003c(u16 *out, u16 *a, u16 *e, s32 n, u16 *m) {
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
    buf = data_02121dec(n * 0x16);
    if (buf == 0) return;
    i = 0;
    func_020d5174(buf, 0, n * 0x16);
    t1 = buf + n;
    t2 = t1 + n;
    t3 = t2 + n;
    t4 = t3 + n;
    t5 = t4 + n;
    t6 = t5 + n;
    len = func_020bf884(m, n);
    buf[len] = 1;
    func_020bfeb4(t1, buf, m, n, t2);
    func_020bfa74(t3, buf, t1, n);
    func_020bf9f4(t1, t3, 1, n);
    func_020bfbf0(t1, t1, m, 0, n, t6);
    func_020bfa74(t2, a, buf, n);
    func_020bfbf0(0, t2, m, t2, n, t6);
    func_020bfbf0(0, buf, m, out, n, t6);
    bits = len * 16;
    for (; i < bits; i++) {
        func_020bff80(out, t5, (u16 *)1, n, len, m, t1, t3, t4);
        if ((0x8000U >> (i & 0xf)) & e[len - (i >> 4) - 1]) {
            func_020bff80(out, t5, t2, n, len, m, t1, t3, t4);
        }
    }
    func_020bff80(out, t5, 0, n, len, m, t1, t3, t4);
    data_02121e1c(buf);
}

#pragma thumb reset
