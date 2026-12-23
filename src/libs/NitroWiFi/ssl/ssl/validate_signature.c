#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x468];
    u8 digest[0x14];  /* 0x468 */
    u32 digestlen;    /* 0x47c */
    u8 pad480[0x5a4 - 0x480];
    u8 *sig;          /* 0x5a4 */
    s32 siglen;       /* 0x5a8 */
} UnkStruct_020bcf6c;

typedef struct {
    u32 pad0;
    s32 modlen;  /* 0x04 */
    u8 *mod;     /* 0x08 */
    s32 explen;  /* 0x0c */
    u8 *exp;     /* 0x10 */
} UnkStruct_020bcf6c_Key;

extern void *(*CPSiAlloc)(u32 size);
extern void (*CPSiFree)(void *p);
void CPSi_big_from_char(u16 *r, const u8 *in, s32 len, s32 n);
void CPSi_char_from_big(u8 *out, const u16 *a, s32 len, s32 n);
void CPSi_big_power(u16 *r, u16 *a, u16 *e, s32 n, u16 *m);
s32 enter_computebound(void);
void exit_computebound(s32 p0);
s32 memcmp(const void *a, const void *b, u32 n);

s32 validate_signature(UnkStruct_020bcf6c *ssl, UnkStruct_020bcf6c_Key *k) {
    u16 *buf;
    u16 *a;
    u16 *b;
    u16 *c;
    s32 n;
    s32 t;
    s32 ret;
    s32 i;
    s32 j;
    u8 *p;
    if (ssl->sig == 0 || ssl->siglen == 0 || k->exp == 0 || k->explen == 0 || k->mod == 0 || k->modlen == 0) return 2;
    n = k->modlen * 2 / 2;
    buf = CPSiAlloc(n * 8);
    if (buf == 0) return 2;
    a = buf + n;
    b = a + n;
    c = b + n;
    CPSi_big_from_char(a, ssl->sig, ssl->siglen, n);
    CPSi_big_from_char(b, k->exp, k->explen, n);
    CPSi_big_from_char(c, k->mod, k->modlen, n);
    t = enter_computebound();
    CPSi_big_power(buf, a, b, n, c);
    exit_computebound(t);
    p = (u8 *)a;
    CPSi_char_from_big(p, buf, k->modlen, n);
    ret = 0;
    if (p[0] != 0 || p[1] != 1) {
        ret = 2;
    } else {
        for (i = 2; i < k->modlen; i++) {
            if (p[i] != 0xff) break;
        }
        j = i + 1;
        if (j >= k->modlen || p[i] != 0 || p[j] != 0x30 ||
            memcmp(ssl->digest, p + k->modlen - ssl->digestlen, ssl->digestlen) != 0) {
            ret = 2;
        }
    }
    CPSiFree(buf);
    return ret;
}

#pragma thumb reset
