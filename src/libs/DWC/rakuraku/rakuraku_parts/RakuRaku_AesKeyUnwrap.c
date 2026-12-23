// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/MSL/common/mem.h"

typedef struct UnkStruct_0207a76c_Blk8 UnkStruct_0207a76c_Blk8;
typedef struct UnkStruct_0207a76c_Ctx UnkStruct_0207a76c_Ctx;

struct UnkStruct_0207a76c_Blk8 {
    u8 b[8];
};

struct UnkStruct_0207a76c_Ctx {
    u8 data[0x140];
};

#pragma thumb on

BOOL RakuRaku_AesKeyUnwrap(u8 *out, const u8 *in, u32 len, const u8 *key, u32 keylen) {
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
    rounds = rijndaelKeySetupDec((u32 *)&ctx, key, keylen << 3);
    __memcpy(b, in, 8);
    in += 8;
    memcpy(out, in, len - 1);
    for (j = 5; j >= 0; j--) {
        for (i = n; i > 0; i--) {
            t = (u64)n * j + i;
            tb = ((t & 0xffULL) << 56) | ((t & 0xff00ULL) << 40) | ((t & 0xff0000ULL) << 24) |
                 ((t & 0xff000000ULL) << 8) | ((t & 0xff00000000ULL) >> 8) |
                 ((t & 0xff0000000000ULL) >> 24) | ((t & 0xff000000000000ULL) >> 40) |
                 ((t & 0xff00000000000000ULL) >> 56);
            RakuRaku_Xor64(b, (u8 *)&tb, b);
            r = out + (i - 1) * 8;
            *(UnkStruct_0207a76c_Blk8 *)(b + 8) = *(UnkStruct_0207a76c_Blk8 *)r;
            ((void (*)(UnkStruct_0207a76c_Ctx *, s32, const u8 *, u8 *))rijndaelDecrypt)(&ctx, rounds, b, b);
            *(UnkStruct_0207a76c_Blk8 *)r = *(UnkStruct_0207a76c_Blk8 *)(b + 8);
        }
    }
    if (memcmp(iv, b, 8) != 0) {
        ok = FALSE;
    }
    return ok;
}

#pragma thumb reset
