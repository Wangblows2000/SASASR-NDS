#include <nitro/types.h>

#pragma thumb on

u32 R_sha1(s32 i, u32 *w);
void long_from_char_sha1(u32 *out, const u8 *in, u32 len);

#define ROL_(x, n) (((x) << (n)) | ((x) >> (32 - (n))))
#define F1_(b, c, d) ((((c) ^ (d)) & (b)) ^ (d))
#define F2_(b, c, d) ((b) ^ (c) ^ (d))
#define F3_(b, c, d) (((b) & ((c) | (d))) | ((c) & (d)))
#define K1_ 0x5a827999
#define K2_ 0x6ed9eba1
#define K3_ 0x8f1bbcdc
#define K4_ 0xca62c1d6

#define R_(a, b, c, d, e, f, k, w)               \
    e += ROL_(a, 5) + f(b, c, d) + (w) + (k);    \
    b = ROL_(b, 30);

void CPSi_sha1_block(u32 *h, const u8 *data) {
    u32 w[16];
    u32 a, b, c, d, e;
    s32 i, j;
    u32 *p;

    a = h[0];
    b = h[1];
    c = h[2];
    d = h[3];
    e = h[4];
    long_from_char_sha1(w, data, 0x40);

    for (i = 0, j = 0; j < 3; i += 5, j++) {
        p = &w[i];
        R_(a, b, c, d, e, F1_, K1_, p[0]);
        R_(e, a, b, c, d, F1_, K1_, p[1]);
        R_(d, e, a, b, c, F1_, K1_, p[2]);
        R_(c, d, e, a, b, F1_, K1_, p[3]);
        R_(b, c, d, e, a, F1_, K1_, p[4]);
    }
    R_(a, b, c, d, e, F1_, K1_, w[15]);
    j = 0;
    R_(e, a, b, c, d, F1_, K1_, R_sha1(0, w));
    R_(d, e, a, b, c, F1_, K1_, R_sha1(1, w));
    R_(c, d, e, a, b, F1_, K1_, R_sha1(2, w));
    R_(b, c, d, e, a, F1_, K1_, R_sha1(3, w));

    for (i = 4; j < 4; j++) {
        R_(a, b, c, d, e, F2_, K2_, R_sha1(i, w));
        R_(e, a, b, c, d, F2_, K2_, R_sha1(i + 1, w));
        i = (i + 2) & 15;
        R_(d, e, a, b, c, F2_, K2_, R_sha1(i, w));
        R_(c, d, e, a, b, F2_, K2_, R_sha1(i + 1, w));
        R_(b, c, d, e, a, F2_, K2_, R_sha1(i + 2, w));
        i += 3;
    }
    for (j = 0; j < 4; j++) {
        R_(a, b, c, d, e, F3_, K3_, R_sha1(i, w));
        R_(e, a, b, c, d, F3_, K3_, R_sha1(i + 1, w));
        R_(d, e, a, b, c, F3_, K3_, R_sha1(i + 2, w));
        i = (i + 3) & 15;
        R_(c, d, e, a, b, F3_, K3_, R_sha1(i, w));
        R_(b, c, d, e, a, F3_, K3_, R_sha1(i + 1, w));
        i += 2;
    }
    for (j = 0; j < 4; j++) {
        R_(a, b, c, d, e, F2_, K4_, R_sha1(i, w));
        R_(e, a, b, c, d, F2_, K4_, R_sha1(i + 1, w));
        R_(d, e, a, b, c, F2_, K4_, R_sha1(i + 2, w));
        R_(c, d, e, a, b, F2_, K4_, R_sha1(i + 3, w));
        i = (i + 4) & 15;
        R_(b, c, d, e, a, F2_, K4_, R_sha1(i, w));
        i += 1;
    }
    h[0] += a;
    h[1] += b;
    h[2] += c;
    h[3] += d;
    h[4] += e;
}

#pragma thumb reset
