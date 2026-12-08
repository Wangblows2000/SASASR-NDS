#include <nitro/types.h>
#include <w47/sha1.h>

#pragma thumb on

void func_020d09a4(void *digest, const void *data, u32 len) {
    W47_Sha1Ctx ctx;
    func_020d0794(&ctx);
    func_020d07c8(&ctx, data, len);
    func_020d084c(&ctx, digest);
}

#pragma thumb reset
