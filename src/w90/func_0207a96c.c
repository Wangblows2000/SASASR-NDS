// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

#define LOAD_BE32(p) (((u32)(p)[0] << 24) ^ ((u32)(p)[1] << 16) ^ ((u32)(p)[2] << 8) ^ ((u32)(p)[3]))

extern const u32 data_020fac3c[];
extern const u32 data_020fc864[];

s32 func_0207a96c(u32 *rk, const u8 *key, s32 bits) {
    s32 i = 0;
    u32 t;

    rk[0] = LOAD_BE32(key);
    rk[1] = LOAD_BE32(key + 4);
    rk[2] = LOAD_BE32(key + 8);
    rk[3] = LOAD_BE32(key + 12);
    if (bits == 128) {
        for (;;) {
            t = rk[3];
            rk[4] = rk[0] ^ (data_020fc864[(t >> 16) & 0xff] & 0xff000000) ^
                    (data_020fc864[(t >> 8) & 0xff] & 0x00ff0000) ^
                    (data_020fc864[t & 0xff] & 0x0000ff00) ^
                    (data_020fc864[t >> 24] & 0x000000ff) ^ data_020fac3c[i];
            rk[5] = rk[1] ^ rk[4];
            rk[6] = rk[2] ^ rk[5];
            rk[7] = rk[3] ^ rk[6];
            if (++i >= 10) {
                return 10;
            }
            rk += 4;
        }
    }
    rk[4] = LOAD_BE32(key + 16);
    rk[5] = LOAD_BE32(key + 20);
    if (bits == 192) {
        for (;;) {
            t = rk[5];
            rk[6] = rk[0] ^ (data_020fc864[(t >> 16) & 0xff] & 0xff000000) ^
                    (data_020fc864[(t >> 8) & 0xff] & 0x00ff0000) ^
                    (data_020fc864[t & 0xff] & 0x0000ff00) ^
                    (data_020fc864[t >> 24] & 0x000000ff) ^ data_020fac3c[i];
            rk[7] = rk[1] ^ rk[6];
            rk[8] = rk[2] ^ rk[7];
            rk[9] = rk[3] ^ rk[8];
            if (++i >= 8) {
                return 12;
            }
            rk[10] = rk[4] ^ rk[9];
            rk[11] = rk[5] ^ rk[10];
            rk += 6;
        }
    }
    rk[6] = LOAD_BE32(key + 24);
    rk[7] = LOAD_BE32(key + 28);
    if (bits == 256) {
        for (;;) {
            t = rk[7];
            rk[8] = rk[0] ^ (data_020fc864[(t >> 16) & 0xff] & 0xff000000) ^
                    (data_020fc864[(t >> 8) & 0xff] & 0x00ff0000) ^
                    (data_020fc864[t & 0xff] & 0x0000ff00) ^
                    (data_020fc864[t >> 24] & 0x000000ff) ^ data_020fac3c[i];
            rk[9] = rk[1] ^ rk[8];
            rk[10] = rk[2] ^ rk[9];
            rk[11] = rk[3] ^ rk[10];
            if (++i >= 7) {
                return 14;
            }
            t = rk[11];
            rk[12] = rk[4] ^ (data_020fc864[t >> 24] & 0xff000000) ^
                     (data_020fc864[(t >> 16) & 0xff] & 0x00ff0000) ^
                     (data_020fc864[(t >> 8) & 0xff] & 0x0000ff00) ^
                     (data_020fc864[t & 0xff] & 0x000000ff);
            rk[13] = rk[5] ^ rk[12];
            rk[14] = rk[6] ^ rk[13];
            rk[15] = rk[7] ^ rk[14];
            rk += 8;
        }
    }
    return 0;
}

#pragma thumb reset
