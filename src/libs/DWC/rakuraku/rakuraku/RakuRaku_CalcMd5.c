// cc: 2.0/sp2p3
#include <w26/md5.h>

#pragma thumb on

void RakuRaku_CalcMd5(u8 *digest, const u8 *in, u32 len) {
    Md5Ctx ctx;
    MD5Init_rakuraku(&ctx);
    MD5Update_rakuraku(&ctx, in, len);
    MD5Final_rakuraku(digest, &ctx);
}

#pragma thumb reset
