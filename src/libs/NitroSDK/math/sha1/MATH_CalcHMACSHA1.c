#include <nitro/types.h>
#include <w47/sha1.h>

#pragma thumb on

typedef struct {
    u32 digestLen;
    u32 blockLen;
    void *ctx;
    void *work;
    void (*init)(W47_Sha1Ctx *);
    void (*update)(W47_Sha1Ctx *, const void *, u32);
    void (*final)(W47_Sha1Ctx *, void *);
} UnkStruct_020d09cc;

extern const UnkStruct_020d09cc sHmacParam_sha1;
void MATHi_CalcHMAC(void *digest, const void *data, u32 len, const void *key, u32 keyLen, UnkStruct_020d09cc *param);

void MATH_CalcHMACSHA1(void *digest, const void *data, u32 len, const void *key, u32 keyLen) {
    W47_Sha1Ctx ctx;
    u8 work[20];
    UnkStruct_020d09cc param = sHmacParam_sha1;
    param.ctx = &ctx;
    param.work = work;
    param.init = MATH_SHA1Init;
    param.update = MATH_SHA1Update;
    param.final = MATH_SHA1GetHash;
    MATHi_CalcHMAC(digest, data, len, key, keyLen, &param);
}

#pragma thumb reset
