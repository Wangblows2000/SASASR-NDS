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

extern void *(*data_02121dec)(u32 size);
extern void (*data_02121e1c)(void *p);
void func_020c0198(u16 *r, const u8 *in, s32 len, s32 n);
void func_020c01d0(u8 *out, const u16 *a, s32 len, s32 n);
void func_020bfda0(u16 *r, u16 *a, u16 *e, s32 n, u16 *m);
s32 func_020bca8c(void);
void func_020bcabc(s32 p0);
s32 func_020e1324(const void *a, const void *b, u32 n);

s32 func_020bcf6c(UnkStruct_020bcf6c *ssl, UnkStruct_020bcf6c_Key *k) {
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
    buf = data_02121dec(n * 8);
    if (buf == 0) return 2;
    a = buf + n;
    b = a + n;
    c = b + n;
    func_020c0198(a, ssl->sig, ssl->siglen, n);
    func_020c0198(b, k->exp, k->explen, n);
    func_020c0198(c, k->mod, k->modlen, n);
    t = func_020bca8c();
    func_020bfda0(buf, a, b, n, c);
    func_020bcabc(t);
    p = (u8 *)a;
    func_020c01d0(p, buf, k->modlen, n);
    ret = 0;
    if (p[0] != 0 || p[1] != 1) {
        ret = 2;
    } else {
        for (i = 2; i < k->modlen; i++) {
            if (p[i] != 0xff) break;
        }
        j = i + 1;
        if (j >= k->modlen || p[i] != 0 || p[j] != 0x30 ||
            func_020e1324(ssl->digest, p + k->modlen - ssl->digestlen, ssl->digestlen) != 0) {
            ret = 2;
        }
    }
    data_02121e1c(buf);
    return ret;
}

#pragma thumb reset
