#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMd5_020d026c {
    u32 h[4];      /* 0x00 */
    u32 len[2];    /* 0x10 */
    u32 buf[16];   /* 0x18 */
} UnkMd5_020d026c;

extern const u32 data_02113b48[64];
extern const u32 data_02113a88[48];

#define ROTL_020d026c(v, s) (((v) << (s)) | ((v) >> (32 - (s))))
static inline u32 ROTL_V(u32 v, int s) { return (v << s) | (v >> (32 - s)); }

static inline u32 F_020d026c(u32 x, u32 y, u32 z) { return (x & y) | (~x & z); }
static inline u32 G_020d026c(u32 x, u32 y, u32 z) { return (x & z) | (y & ~z); }
static inline u32 H_020d026c(u32 x, u32 y, u32 z) { return x ^ y ^ z; }
static inline u32 I_020d026c(u32 x, u32 y, u32 z) { return y ^ (x | ~z); }

void func_020d026c(UnkMd5_020d026c *ctx) {
    u32 a = ctx->h[0];
    u32 b = ctx->h[1];
    u32 c = ctx->h[2];
    u32 d = ctx->h[3];
    const u32 *x = ctx->buf;
    const u32 *p = x;
    const u32 *k = data_02113b48;
    const u32 *idx;
    int i;
    int n;
    int m;
    int j;
    u32 v;

    for (i = 0; i < 4; i++) {
        a = b + ROTL_V(a + F_020d026c(b, c, d) + *p++ + *k++, 7);
        d = a + ROTL_V(d + F_020d026c(a, b, c) + *p++ + *k++, 12);
        c = d + ROTL_V(c + F_020d026c(d, a, b) + *p++ + *k++, 17);
        b = c + ROTL_V(b + F_020d026c(c, d, a) + *p++ + *k++, 22);
    }
    idx = data_02113a88;
    for (j = 0; j < 4; j++) {
        a = b + ROTL_V(a + G_020d026c(b, c, d) + x[*idx++] + *k++, 5);
        d = a + ROTL_V(d + G_020d026c(a, b, c) + x[*idx++] + *k++, 9);
        c = d + ROTL_V(c + G_020d026c(d, a, b) + x[*idx++] + *k++, 14);
        b = c + ROTL_V(b + G_020d026c(c, d, a) + x[*idx++] + *k++, 20);
    }
    for (m = 0; m < 4; m++) {
        a = b + ROTL_V(a + H_020d026c(b, c, d) + x[*idx++] + *k++, 4);
        d = a + ROTL_V(d + H_020d026c(a, b, c) + x[*idx++] + *k++, 11);
        c = d + ROTL_V(c + H_020d026c(d, a, b) + x[*idx++] + *k++, 16);
        b = c + ROTL_V(b + H_020d026c(c, d, a) + x[*idx++] + *k++, 23);
    }
    for (n = 0; n < 4; n++) {
        a = b + ROTL_V(a + I_020d026c(b, c, d) + x[*idx++] + *k++, 6);
        d = a + ROTL_V(d + I_020d026c(a, b, c) + x[*idx++] + *k++, 10);
        c = d + ROTL_V(c + I_020d026c(d, a, b) + x[*idx++] + *k++, 15);
        b = c + ROTL_V(b + I_020d026c(c, d, a) + x[*idx++] + *k++, 21);
    }
    ctx->h[0] += a;
    ctx->h[1] += b;
    ctx->h[2] += c;
    ctx->h[3] += d;
}

#pragma thumb reset
