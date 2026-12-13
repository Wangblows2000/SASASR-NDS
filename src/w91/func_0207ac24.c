// cc: 2.0/sp2p3
#include <nitro/types.h>

extern const u32 data_020fc864[256];
extern const u32 data_020fb064[256];
extern const u32 data_020fac64[256];
extern const u32 data_020fcc64[256];
extern const u32 data_020fd064[256];

int func_0207a96c(u32 *rk, const u8 *key, int bits);

#pragma thumb on
int func_0207ac24(u32 *rk, const u8 *key, int bits)
{
    int rounds;
    int i, j;
    u32 t;

    rounds = func_0207a96c(rk, key, bits);
    for (i = 0, j = 4 * rounds; i < j; i += 4, j -= 4) {
        t = rk[i]; rk[i] = rk[j]; rk[j] = t;
        t = rk[i + 1]; rk[i + 1] = rk[j + 1]; rk[j + 1] = t;
        t = rk[i + 2]; rk[i + 2] = rk[j + 2]; rk[j + 2] = t;
        t = rk[i + 3]; rk[i + 3] = rk[j + 3]; rk[j + 3] = t;
    }
    for (i = 1; i < rounds; i++) {
        rk += 4;
        rk[0] = data_020fcc64[data_020fc864[rk[0] >> 24] & 0xff] ^
                data_020fd064[data_020fc864[(rk[0] >> 16) & 0xff] & 0xff] ^
                data_020fac64[data_020fc864[(rk[0] >> 8) & 0xff] & 0xff] ^
                data_020fb064[data_020fc864[rk[0] & 0xff] & 0xff];
        rk[1] = data_020fcc64[data_020fc864[rk[1] >> 24] & 0xff] ^
                data_020fd064[data_020fc864[(rk[1] >> 16) & 0xff] & 0xff] ^
                data_020fac64[data_020fc864[(rk[1] >> 8) & 0xff] & 0xff] ^
                data_020fb064[data_020fc864[rk[1] & 0xff] & 0xff];
        rk[2] = data_020fcc64[data_020fc864[rk[2] >> 24] & 0xff] ^
                data_020fd064[data_020fc864[(rk[2] >> 16) & 0xff] & 0xff] ^
                data_020fac64[data_020fc864[(rk[2] >> 8) & 0xff] & 0xff] ^
                data_020fb064[data_020fc864[rk[2] & 0xff] & 0xff];
        rk[3] = data_020fcc64[data_020fc864[rk[3] >> 24] & 0xff] ^
                data_020fd064[data_020fc864[(rk[3] >> 16) & 0xff] & 0xff] ^
                data_020fac64[data_020fc864[(rk[3] >> 8) & 0xff] & 0xff] ^
                data_020fb064[data_020fc864[rk[3] & 0xff] & 0xff];
    }
    return rounds;
}
#pragma thumb reset
