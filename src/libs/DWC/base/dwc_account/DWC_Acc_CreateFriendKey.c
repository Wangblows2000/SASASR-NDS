#include <nitro/types.h>

#pragma thumb on

void MATHi_CRC8InitTable(void *ctx, u32 poly);
u8 MATH_CalcCRC8(void *ctx, const void *data, u32 len);
void MATH_MD5Init(void *ctx);
void MATH_MD5Update(void *ctx, const void *data, u32 len);
void MATH_MD5GetHash(void *ctx, void *digest);

u64 DWC_Acc_CreateFriendKey(u32 id, u32 key, s32 mode) {
    u8 crc[0x100];
    u8 md5[0x58];
    u8 digest[0x10];
    u32 in[2];
    u32 h;
    in[0] = id;
    in[1] = key;
    switch (mode) {
    case 0:
        MATHi_CRC8InitTable(crc, 7);
        h = MATH_CalcCRC8(crc, in, 8) & 0x7f;
        break;
    case 1:
    default:
        MATH_MD5Init(md5);
        MATH_MD5Update(md5, in, 8);
        MATH_MD5GetHash(md5, digest);
        h = (digest[0] >> 1) & 0x7f;
        break;
    }
    return ((u64)h << 32) | id;
}

#pragma thumb reset
