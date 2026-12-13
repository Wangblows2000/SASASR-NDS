// cc: 2.0/sp2p3
#include <nitro/types.h>

extern const u32 data_020fb864[256];
extern const u32 data_020fbc64[256];
extern const u32 data_020fc064[256];
extern const u32 data_020fc464[256];
extern const u32 data_020fc864[256];

#define LD32(p) (((u32)(p)[0] << 24) ^ ((u32)(p)[1] << 16) ^ ((u32)(p)[2] << 8) ^ ((u32)(p)[3]))
#define ST32(p, v) { (p)[0] = (u8)((v) >> 24); (p)[1] = (u8)((v) >> 16); (p)[2] = (u8)((v) >> 8); (p)[3] = (u8)(v); }
#define RND(a, b, c, d, k) \
    (data_020fb864[(a) >> 24] ^ data_020fbc64[((b) >> 16) & 0xff] ^ \
     data_020fc064[((c) >> 8) & 0xff] ^ data_020fc464[(d) & 0xff] ^ (k))
#define LAST(a, b, c, d, k) \
    ((data_020fc864[(a) >> 24] & 0xff000000) ^ (data_020fc864[((b) >> 16) & 0xff] & 0x00ff0000) ^ \
     (data_020fc864[((c) >> 8) & 0xff] & 0x0000ff00) ^ (data_020fc864[(d) & 0xff] & 0x000000ff) ^ (k))

#pragma thumb on
void func_0207adb4(const u32 *rk, int nr, const u8 *in, u8 *out)
{
    u32 s0, s1, s2, s3;
    u32 t0, t1, t2, t3;
    int r;

    s0 = LD32(in) ^ rk[0];
    s1 = LD32(in + 4) ^ rk[1];
    s2 = LD32(in + 8) ^ rk[2];
    s3 = LD32(in + 12) ^ rk[3];

    r = nr >> 1;
    for (;;) {
        t0 = RND(s0, s1, s2, s3, rk[4]);
        t1 = RND(s1, s2, s3, s0, rk[5]);
        t2 = RND(s2, s3, s0, s1, rk[6]);
        t3 = RND(s3, s0, s1, s2, rk[7]);
        rk += 8;
        if (--r == 0) {
            break;
        }
        s0 = RND(t0, t1, t2, t3, rk[0]);
        s1 = RND(t1, t2, t3, t0, rk[1]);
        s2 = RND(t2, t3, t0, t1, rk[2]);
        s3 = RND(t3, t0, t1, t2, rk[3]);
    }

    s0 = LAST(t0, t1, t2, t3, rk[0]);
    ST32(out, s0);
    s1 = LAST(t1, t2, t3, t0, rk[1]);
    ST32(out + 4, s1);
    s2 = LAST(t2, t3, t0, t1, rk[2]);
    ST32(out + 8, s2);
    s3 = LAST(t3, t0, t1, t2, rk[3]);
    ST32(out + 12, s3);
}
#pragma thumb reset
