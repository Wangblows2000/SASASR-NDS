#include <nitro/types.h>
#include <w47/sha1.h>

#pragma thumb on

void MATH_CalcSHA1(void *digest, const void *data, u32 len) {
    W47_Sha1Ctx ctx;
    MATH_SHA1Init(&ctx);
    MATH_SHA1Update(&ctx, data, len);
    MATH_SHA1GetHash(&ctx, digest);
}

#pragma thumb reset
