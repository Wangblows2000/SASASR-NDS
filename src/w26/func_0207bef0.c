// cc: 2.0/sp2p3
#include <w26/md5.h>

#pragma thumb on

void func_0207bef0(u8 *digest, const u8 *in, u32 len) {
    Md5Ctx ctx;
    func_0207b52c(&ctx);
    func_0207b554(&ctx, in, len);
    func_0207b5cc(digest, &ctx);
}

#pragma thumb reset
