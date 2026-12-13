#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pre[0x30];     /* 0x000 */
    u8 pad30[0x455 - 0x30];
    u8 state;         /* 0x455 */
    u8 pad456[0x494 - 0x456];
    u8 mod[0x100];    /* 0x494 */
    s32 modlen;       /* 0x594 */
    u8 exp[8];        /* 0x598 */
    s32 explen;       /* 0x5a0 */
    u8 pad5a4[8];
    u8 flag5ac;       /* 0x5ac */
} UnkStruct_020be5c4_Ssl;

typedef struct {
    u8 pad0[0xc];
    UnkStruct_020be5c4_Ssl *ssl; /* 0x0c */
} UnkStruct_020be5c4;

extern void *(*data_02121dec)(u32 size);
extern void (*data_02121e1c)(void *p);
extern u8 data_020fe120[];
void func_020c0198(u16 *r, const u8 *in, s32 len, s32 n);
void func_020bfda0(u16 *r, u16 *a, u16 *e, s32 n, u16 *m);
s32 func_020bca8c(void);
void func_020bcabc(s32 p0);
void func_020be2cc(u8 *out, s32 len);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020bdf08(UnkStruct_020be5c4_Ssl *ssl, u8 *buf, u32 len);
u32 func_020bb8b0(u8 *d1, u32 l1, u8 *d2, u32 l2, UnkStruct_020be5c4 *c);

void func_020be5c4(UnkStruct_020be5c4 *c) {
    UnkStruct_020be5c4_Ssl *ssl = c->ssl;
    s32 t;
    u16 *a;
    u16 *b;
    u16 *m;
    u8 *pm;
    u16 *buf;
    u8 *out;
    s32 i;
    u8 *p;
    s32 n;
    s32 h;
    if (ssl->flag5ac) {
        func_020bb8b0(data_020fe120, 7, 0, 0, c);
    }
    ssl->pre[0] = 3;
    ssl->pre[1] = 0;
    func_020be2cc(ssl->pre + 2, 0x2e);
    n = ssl->modlen;
    h = n * 2 / 2;
    pm = data_02121dec(n);
    if (pm == 0) {
        ssl->state = 9;
        return;
    }
    pm[0] = 0;
    pm[1] = 2;
    func_020be2cc(pm + 2, n - 0x33);
    pm[(u32)(n - 0x31)] = 0;
    func_020d5208(ssl, pm + n - 0x30, 0x30);
    buf = data_02121dec(h * 8);
    if (buf == 0) {
        data_02121e1c(pm);
        ssl->state = 9;
        return;
    }
    a = buf + h;
    b = a + h;
    m = b + h;
    func_020c0198(a, pm, n, h);
    func_020c0198(b, ssl->exp, ssl->explen, h);
    func_020c0198(m, ssl->mod, n, h);
    t = func_020bca8c();
    func_020bfda0(buf, a, b, h, m);
    func_020bcabc(t);
    out = data_02121dec(n + 0x49);
    if (out == 0) {
        data_02121e1c(pm);
        data_02121e1c(buf);
        ssl->state = 9;
        return;
    }
    out[0] = 0x16;
    out[1] = 3;
    out[2] = 0;
    out[3] = (n + 4) >> 8;
    out[4] = n + 4;
    out[5] = 0x10;
    out[6] = n >> 16;
    out[7] = n >> 8;
    out[8] = n;
    p = out + 9;
    if (n & 1) {
        *p++ = buf[n / 2];
    }
    for (i = n / 2 - 1; i >= 0; i--) {
        *p++ = buf[i] >> 8;
        *p++ = buf[i];
    }
    func_020bb8b0(out, n + 9, 0, 0, c);
    func_020bdf08(ssl, out + 5, n + 4);
    data_02121e1c(out);
    data_02121e1c(buf);
    data_02121e1c(pm);
}

#pragma thumb reset
