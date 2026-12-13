#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    s8 *key1;   /* 0x04 */
    u32 f8;
    s8 *key2;   /* 0x0c */
} UnkStruct_0210c034;

extern UnkStruct_0210c034 data_0210c034;
extern u8 data_020fab74[];
extern u8 data_020fab81[];
void func_020d5208(const void *src, void *dst, u32 n);

void func_02070b10(u8 *src, u8 *dst) {
    u8 tmp[16];
    s32 i;

    for (i = 0; i < 13; i++) {
        dst[i] = src[i] ^ src[i % 7 + 0xd];
    }
    for (i = 0; i < 7; i++) {
        dst[i + 3] ^= src[i + 0xd];
    }
    for (i = 0; i < 13; i++) {
        dst[i] ^= data_0210c034.key1[i];
    }
    func_020d5208(dst, tmp, 13);
    for (i = 0; i < 13; i++) {
        dst[data_020fab74[i]] = tmp[i];
    }
    for (i = 0; i < 13; i++) {
        dst[i] ^= data_0210c034.key2[i];
    }
    for (i = 0; i < 13; i++) {
        dst[i] = (data_020fab81[(dst[i] >> 4) & 0xf] << 4) | data_020fab81[dst[i] & 0xf];
    }
    for (i = 0; i < 3; i++) {
        dst[i] ^= dst[i + 6];
        dst[i + 3] ^= dst[i + 9];
        dst[i + 6] ^= *(volatile u8 *)&dst[i + 3];
        dst[i + 9] ^= dst[i];
        dst[12] = dst[i] ^ dst[12];
    }
}

#pragma thumb reset
