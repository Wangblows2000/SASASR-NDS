#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 len0;   /* 0x00 */
    u8 *p04;    /* 0x04 */
    s32 len08;  /* 0x08 */
    u8 *p0c;    /* 0x0c */
    s32 len10;  /* 0x10 */
    u8 *p14;    /* 0x14 */
    s32 len18;  /* 0x18 */
    u8 *p1c;    /* 0x1c */
    s32 len20;  /* 0x20 */
    u8 *p24;    /* 0x24 */
    s32 len28;  /* 0x28 */
    u8 *p2c;    /* 0x2c */
} UnkStruct_020bd5d0;

extern void *(*data_02121dec)(u32 size);
extern void (*data_02121e1c)(void *p);
void func_020c0198(u16 *r, const u8 *in, s32 len, s32 n);
void func_020c01d0(u8 *out, const u16 *a, s32 len, s32 n);
void func_020c003c(u16 *r, u16 *a, u16 *e, s32 n, u16 *m);
s32 func_020bca8c(void);
void func_020bcabc(s32 p0);
void func_020bf984(u16 *r, const u16 *a, const u16 *b, s32 n);
void func_020bfa74(u16 *r, const u16 *a, const u16 *b, s32 n);
void func_020bf8c4(u16 *r, const u16 *a, const u16 *b, s32 n);
s32 func_020bf89c(u16 *a, s32 n);
void func_020bf960(u16 *a, s32 n);
void func_020bfbf0(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp);

void func_020bd5d0(u8 *out, const u8 *in, UnkStruct_020bd5d0 *k) {
    s32 t;
    u16 *p2;
    u16 *p3;
    u16 *p4;
    u16 *p5;
    u16 *p6;
    u16 *p7;
    u16 *buf;
    u16 *p1;
    s32 n;
    if (k == 0 || k->len0 == 0) return;
    n = k->len0 * 2 / 2 + 1;
    buf = data_02121dec(n * 0x14);
    if (buf == 0) return;
    p1 = buf + n;
    p2 = p1 + n;
    p3 = p2 + n;
    p4 = p3 + n;
    p5 = p4 + n;
    p6 = p5 + n;
    p7 = p6 + n;
    func_020c0198(buf, in, k->len0, n);
    func_020c0198(p1, k->p1c, k->len18, n);
    func_020c0198(p5, k->p0c, k->len08, n);
    t = func_020bca8c();
    func_020c003c(p3, buf, p1, n, p5);
    func_020c0198(p1, k->p24, k->len20, n);
    func_020c0198(p5, k->p14, k->len10, n);
    func_020c003c(p4, buf, p1, n, p5);
    func_020bcabc(t);
    func_020bf984(buf, p3, p4, n);
    func_020c0198(p1, k->p2c, k->len28, n);
    func_020bfa74(p2, buf, p1, n);
    func_020c0198(p1, k->p14, k->len10, n);
    func_020bfa74(buf, p2, p1, n);
    func_020bf8c4(p2, buf, p4, n);
    func_020c0198(p1, k->p04, k->len0, n);
    if (func_020bf89c(p2, n) < 0) {
        func_020bf960(p2, n);
        func_020bfbf0(0, p2, p1, p6, n, p7);
        func_020bf984(p6, p1, p6, n);
    } else {
        func_020bfbf0(0, p2, p1, p6, n, p7);
    }
    func_020c01d0(out, p6, 0x30, n);
    data_02121e1c(buf);
}

#pragma thumb reset
