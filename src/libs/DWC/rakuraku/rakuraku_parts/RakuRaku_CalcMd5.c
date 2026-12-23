// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

/* MD5 context used by MD5Init_rakuraku/MD5Update_rakuraku/MD5Final_rakuraku (size 0x58) */

#pragma thumb on

void RakuRaku_CalcMd5(u8 *digest, const u8 *in, u32 len) {
    MD5_CTX ctx;
    MD5Init_rakuraku((u8 *)&ctx);
    MD5Update_rakuraku(&ctx, in, len);
    MD5Final_rakuraku(digest, &ctx);
}

#pragma thumb reset
