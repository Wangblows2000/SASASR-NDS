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

extern void *(*CPSiAlloc)(u32 size);
extern void (*CPSiFree)(void *p);
void CPSi_big_from_char(u16 *r, const u8 *in, s32 len, s32 n);
void CPSi_char_from_big(u8 *out, const u16 *a, s32 len, s32 n);
void CPSi_big_montpower(u16 *r, u16 *a, u16 *e, s32 n, u16 *m);
s32 enter_computebound(void);
void exit_computebound(s32 p0);
void CPSi_big_sub(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_mult(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_add(u16 *r, const u16 *a, const u16 *b, s32 n);
s32 CPSi_big_sign(u16 *a, s32 n);
void CPSi_big_negate(u16 *a, s32 n);
void CPSi_big_div(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp);

void decrypt_premaster_secret(u8 *out, const u8 *in, UnkStruct_020bd5d0 *k) {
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
    buf = CPSiAlloc(n * 0x14);
    if (buf == 0) return;
    p1 = buf + n;
    p2 = p1 + n;
    p3 = p2 + n;
    p4 = p3 + n;
    p5 = p4 + n;
    p6 = p5 + n;
    p7 = p6 + n;
    CPSi_big_from_char(buf, in, k->len0, n);
    CPSi_big_from_char(p1, k->p1c, k->len18, n);
    CPSi_big_from_char(p5, k->p0c, k->len08, n);
    t = enter_computebound();
    CPSi_big_montpower(p3, buf, p1, n, p5);
    CPSi_big_from_char(p1, k->p24, k->len20, n);
    CPSi_big_from_char(p5, k->p14, k->len10, n);
    CPSi_big_montpower(p4, buf, p1, n, p5);
    exit_computebound(t);
    CPSi_big_sub(buf, p3, p4, n);
    CPSi_big_from_char(p1, k->p2c, k->len28, n);
    CPSi_big_mult(p2, buf, p1, n);
    CPSi_big_from_char(p1, k->p14, k->len10, n);
    CPSi_big_mult(buf, p2, p1, n);
    CPSi_big_add(p2, buf, p4, n);
    CPSi_big_from_char(p1, k->p04, k->len0, n);
    if (CPSi_big_sign(p2, n) < 0) {
        CPSi_big_negate(p2, n);
        CPSi_big_div(0, p2, p1, p6, n, p7);
        CPSi_big_sub(p6, p1, p6, n);
    } else {
        CPSi_big_div(0, p2, p1, p6, n, p7);
    }
    CPSi_char_from_big(out, p6, 0x30, n);
    CPSiFree(buf);
}

#pragma thumb reset
