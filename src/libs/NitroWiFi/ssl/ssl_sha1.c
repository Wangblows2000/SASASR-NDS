#include <nitro/types.h>
#include "libs/NitroWiFi/ssl/ssl_sha1.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on
void long_from_char_sha1(u32 *out, const u8 *in, u32 len) {
    u32 i;
    for (i = 0; i < len; i += 4)
        *out++ = (in[i] << 24) | (in[i + 1] << 16) | (in[i + 2] << 8) | in[i + 3];
}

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

void CPSi_sha1_init(u8 *p0) {
    MI_CpuFill8(p0, 0, 0x5c);
    *(u32 *)p0 = 0x67452301;
    *(u32 *)((u8 *)p0 + 0x4) = 0xefcdab89;
    *(u32 *)((u8 *)p0 + 0x8) = 0x98badcfe;
    *(u32 *)((u8 *)p0 + 0xc) = 0x10325476;
    *(u32 *)((u8 *)p0 + 0x10) = 0xc3d2e1f0;
}

void CPSi_sha1_calc(CPSSha1Ctx *c, const u8 *in, u32 len) {
    u32 idx;
    u32 i;
    u32 part;
    idx = (c->count[1] >> 3) & 0x3f;
    if ((c->count[1] += len << 3) < (len << 3))
        c->count[0]++;
    c->count[0] += len >> 29;
    part = 0x40 - idx;
    if (len >= part) {
        MI_CpuCopy8(in, &c->buffer[idx], part);
        idx = 0;
        CPSi_sha1_block((u32 *)c, c->buffer);
        for (i = part; i + 0x3f < len; i += 0x40)
            CPSi_sha1_block((u32 *)c, &in[i]);
    } else {
        i = 0;
    }
    MI_CpuCopy8(&in[i], &c->buffer[idx], len - i);
}

void CPSi_sha1_result(CPSSha1Ctx *c, u8 *out) {
    s32 idx;
    s32 n;
    char_from_long_sha1(out, c->count, 8);
    idx = (c->count[1] >> 3) & 0x3f;
    if (idx < 0x38)
        n = 0x38 - idx;
    else
        n = 0x78 - idx;
    CPSi_sha1_calc(c, padding_sha1, n);
    CPSi_sha1_calc(c, out, 8);
    char_from_long_sha1(out, c->state, 0x14);
}

void CPSi_sha1_result_prng(s32 p0, s32 p1) {
    CPSi_sha1_calc((CPSSha1Ctx *)p0, data_0211395d, 0x2c);
    char_from_long_sha1((u8 *)p1, (const u32 *)p0, 0x14);
}

#pragma thumb reset

