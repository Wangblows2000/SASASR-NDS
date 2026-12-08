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

extern const UnkStruct_020d09cc data_0210283c;
void func_020d0a20(void *digest, const void *data, u32 len, const void *key, u32 keyLen, UnkStruct_020d09cc *param);

void func_020d09cc(void *digest, const void *data, u32 len, const void *key, u32 keyLen) {
    W47_Sha1Ctx ctx;
    u8 work[20];
    UnkStruct_020d09cc param = data_0210283c;
    param.ctx = &ctx;
    param.work = work;
    param.init = func_020d0794;
    param.update = func_020d07c8;
    param.final = func_020d084c;
    func_020d0a20(digest, data, len, key, keyLen, &param);
}

#pragma thumb reset
