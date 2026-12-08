#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

void func_02075758(s32, s32);
BOOL func_0208fb90(void);
void func_020758ec(u32, u32, u32);
void func_0208fec4(void);

void func_0208fc00(s32 err, s32 code) {
    if (data_0212043c.ctx == 0 || err == 0) {
        return;
    }
    func_02075758(err, code);
    if (func_0208fb90()) {
        if (data_0212043c.ctx->unk5C) {
            func_020758ec(4, data_0212043c.ctx->unk5C, 0);
            data_0212043c.ctx->unk5C = 0;
        }
        ((void (*)(s32, u8, u32))data_0212043c.ctx->unk2C)(err, data_0212043c.ctx->unk1D, data_0212043c.ctx->unk30);
    }
    func_0208fec4();
}

#pragma thumb reset
