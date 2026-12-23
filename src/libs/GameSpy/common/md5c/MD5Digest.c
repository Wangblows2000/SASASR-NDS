#include <nitro/types.h>
#include <w33/md5.h>

#pragma thumb on

void MD5Init(W33Md5 *ctx);
void MD5Final(u8 *digest, W33Md5 *ctx);
void MD5Print(u8 *in, char *out);

void MD5Digest(const u8 *data, u32 len, char *out) {
    W33Md5 ctx;
    u8 digest[16];
    MD5Init(&ctx);
    MD5Update(&ctx, data, len);
    MD5Final(digest, &ctx);
    MD5Print(digest, out);
}

#pragma thumb reset
