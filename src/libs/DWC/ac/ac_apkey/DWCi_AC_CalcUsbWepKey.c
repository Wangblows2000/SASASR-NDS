#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    s8 *key1;   /* 0x04 */
    u32 f8;
    s8 *key2;   /* 0x0c */
} UnkStruct_0210c034;

extern UnkStruct_0210c034 sKeyStrings_ac_apkey;
extern u8 kUsbKeyPermutation_ac_apkey[];
extern u8 kUsbKeyNibbles_ac_apkey[];
void MI_CpuCopy8(const void *src, void *dst, u32 n);

void DWCi_AC_CalcUsbWepKey(u8 *src, u8 *dst) {
    u8 tmp[16];
    s32 i;

    for (i = 0; i < 13; i++) {
        dst[i] = src[i] ^ src[i % 7 + 0xd];
    }
    for (i = 0; i < 7; i++) {
        dst[i + 3] ^= src[i + 0xd];
    }
    for (i = 0; i < 13; i++) {
        dst[i] ^= sKeyStrings_ac_apkey.key1[i];
    }
    MI_CpuCopy8(dst, tmp, 13);
    for (i = 0; i < 13; i++) {
        dst[kUsbKeyPermutation_ac_apkey[i]] = tmp[i];
    }
    for (i = 0; i < 13; i++) {
        dst[i] ^= sKeyStrings_ac_apkey.key2[i];
    }
    for (i = 0; i < 13; i++) {
        dst[i] = (kUsbKeyNibbles_ac_apkey[(dst[i] >> 4) & 0xf] << 4) | kUsbKeyNibbles_ac_apkey[dst[i] & 0xf];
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
