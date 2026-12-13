// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[8];
} UnkStruct_0207a76c_Blk8;

typedef struct {
    u8 data[0x140];
} UnkStruct_0207a76c_Ctx;

s32 func_0207ac24(UnkStruct_0207a76c_Ctx *ctx, const u8 *key, u32 bits);
void func_020e1294(void *dst, const void *src, u32 n);
void func_0207b170(UnkStruct_0207a76c_Ctx *ctx, s32 rounds, const u8 *in, u8 *out);
void func_0207a924(const u8 *a, const u8 *b, u8 *out);
s32 func_020e1324(const void *a, const void *b, u32 n);

BOOL func_0207a76c(u8 *out, const u8 *in, u32 len, const u8 *key, u32 keylen) {
    UnkStruct_0207a76c_Ctx ctx;
    u8 b[16];
    u64 tb;
    u32 iv[2];
    s32 j;
    s32 rounds;
    BOOL ok;
    s32 n;
    s32 i;
    u64 t;
    u8 *r;

    ok = TRUE;
    iv[0] = 0xa6a6a6a6;
    iv[1] = 0xa6a6a6a6;
    if ((len & 7) || (keylen & 7)) {
        return FALSE;
    }
    n = (len - 1) >> 3;
    if (n < 2) {
        return FALSE;
    }
    rounds = func_0207ac24(&ctx, key, keylen << 3);
    __memcpy(b, in, 8);
    in += 8;
    func_020e1294(out, in, len - 1);
    for (j = 5; j >= 0; j--) {
        for (i = n; i > 0; i--) {
            t = (u64)n * j + i;
            tb = ((t & 0xffULL) << 56) | ((t & 0xff00ULL) << 40) | ((t & 0xff0000ULL) << 24) |
                 ((t & 0xff000000ULL) << 8) | ((t & 0xff00000000ULL) >> 8) |
                 ((t & 0xff0000000000ULL) >> 24) | ((t & 0xff000000000000ULL) >> 40) |
                 ((t & 0xff00000000000000ULL) >> 56);
            func_0207a924(b, (u8 *)&tb, b);
            r = out + (i - 1) * 8;
            *(UnkStruct_0207a76c_Blk8 *)(b + 8) = *(UnkStruct_0207a76c_Blk8 *)r;
            func_0207b170(&ctx, rounds, b, b);
            *(UnkStruct_0207a76c_Blk8 *)r = *(UnkStruct_0207a76c_Blk8 *)(b + 8);
        }
    }
    if (func_020e1324(iv, b, 8) != 0) {
        ok = FALSE;
    }
    return ok;
}

#pragma thumb reset
