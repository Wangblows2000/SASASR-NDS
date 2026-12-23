// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[8];
} UnkStruct_0207a5b4_Blk8;

typedef struct {
    u8 data[0x140];
} UnkStruct_0207a5b4_Ctx;

s32 rijndaelKeySetupEnc(UnkStruct_0207a5b4_Ctx *ctx, const u8 *key, u32 bits);
void memcpy(void *dst, const void *src, u32 n);
void rijndaelEncrypt(UnkStruct_0207a5b4_Ctx *ctx, s32 rounds, const u8 *in, u8 *out);
void RakuRaku_Xor64(const u8 *a, const u8 *b, u8 *out);

BOOL RakuRaku_AesKeyWrap(u8 *out, const u8 *in, u32 len, const u8 *key, u32 keylen) {
    UnkStruct_0207a5b4_Ctx ctx;
    u8 b[16];
    u64 tb;
    u32 iv[2];
    s32 n;
    s32 j;
    s32 rounds;
    s32 i;
    u64 t;
    u8 *r;

    iv[0] = 0xa6a6a6a6;
    iv[1] = 0xa6a6a6a6;
    if ((len & 7) || (keylen & 7)) {
        return FALSE;
    }
    n = len >> 3;
    if (n < 2) {
        return FALSE;
    }
    rounds = rijndaelKeySetupEnc(&ctx, key, keylen << 3);
    memcpy(out + 8, in, len);
    __memcpy(b, iv, 8);
    for (j = 0; j < 6; j++) {
        for (i = 1; i <= n; i++) {
            r = out + (u32)i * 8;
            *(UnkStruct_0207a5b4_Blk8 *)(b + 8) = *(UnkStruct_0207a5b4_Blk8 *)r;
            rijndaelEncrypt(&ctx, rounds, b, b);
            t = (u64)n * j + i;
            tb = ((t & 0xffULL) << 56) | ((t & 0xff00ULL) << 40) | ((t & 0xff0000ULL) << 24) |
                 ((t & 0xff000000ULL) << 8) | ((t & 0xff00000000ULL) >> 8) |
                 ((t & 0xff0000000000ULL) >> 24) | ((t & 0xff000000000000ULL) >> 40) |
                 ((t & 0xff00000000000000ULL) >> 56);
            RakuRaku_Xor64(b, (u8 *)&tb, b);
            *(UnkStruct_0207a5b4_Blk8 *)r = *(UnkStruct_0207a5b4_Blk8 *)(b + 8);
        }
    }
    *(UnkStruct_0207a5b4_Blk8 *)out = *(UnkStruct_0207a5b4_Blk8 *)b;
    return TRUE;
}

#pragma thumb reset
