#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fac20[];
extern u8 data_020fac08[];
void func_020d5208(const void *src, void *dst, u32 n);

u64 func_020748c4(u32 a, u32 b, u32 c, u32 d) {
    union {
        u64 v;
        u8 b[8];
    } u;
    u8 tmp[8];
    s32 i;

    u.v = (((u64)a & 0xffff) << 27) | ((((u64)b & 0xffffff) << 3) | (((u64)d & 3) | (((u64)c & 1) << 2)));
    for (i = 0; i < 6; i++) {
        u.b[i] ^= 0xd6;
    }
    for (i = 0; i < 5; i++) {
        u.b[i] = (data_020fac20[(u.b[i] >> 4) & 0xf] << 4) | data_020fac20[u.b[i] & 0xf];
    }
    func_020d5208(&u, tmp, 8);
    for (i = 0; i < 5; i++) {
        u.b[data_020fac08[i]] = tmp[i];
    }
    u.b[7] = 0;
    u.b[6] = 0;
    u.b[5] &= 7;
    u.v <<= 1;
    u.b[0] |= (u.b[5] >> 3) & 1;
    for (i = 0; i < 6; i++) {
        u.b[i] ^= 0x67;
    }
    u.b[7] = 0;
    u.b[6] = 0;
    u.b[5] &= 7;
    return u.v;
}

#pragma thumb reset
