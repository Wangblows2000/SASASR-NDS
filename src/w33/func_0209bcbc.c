#include <nitro/types.h>
#include <w33/md5.h>

#pragma thumb on

void func_0209b2d0(W33Md5 *ctx);
void func_0209b370(u8 *digest, W33Md5 *ctx);
void func_0209bc84(u8 *in, char *out);

void func_0209bcbc(const u8 *data, u32 len, char *out) {
    W33Md5 ctx;
    u8 digest[16];
    func_0209b2d0(&ctx);
    func_0209b2f8(&ctx, data, len);
    func_0209b370(digest, &ctx);
    func_0209bc84(digest, out);
}

#pragma thumb reset
