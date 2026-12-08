#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

BOOL func_02090e28(void);
s32 func_020a368c(u32, u32, u8 *, u8 *);

s32 func_0208fda4(u32 a0, u8 *a1, u8 *a2) {
    if (data_0212043c.ctx == 0 || !func_02090e28()) {
        return 0;
    }
    if (a0 == 0xffffffff) {
        a0 = *(u32 *)(*(u8 **)data_0212043c.ctx->unk4 + 0x23c);
    }
    if (a1 == 0) {
        a1 = *(u8 **)data_0212043c.ctx->unk4 + 0x3b8;
    }
    if (a2 == 0) {
        a2 = *(u8 **)data_0212043c.ctx->unk4 + 0x4b8;
    }
    return func_020a368c(data_0212043c.ctx->unk4, a0, a1, a2);
}

#pragma thumb reset
