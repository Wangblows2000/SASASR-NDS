#include <nitro/types.h>
#include <w32/ctx.h>

#pragma thumb on

void func_020909c0(s32 code, s32 err);
void func_02093f80(s32 code, s32 err);
void func_0208fc00(s32 code, s32 err);

s32 func_02091b58(s32 res) {
    s32 code;
    s32 err;
    W32Ctx *ctx;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        code = 9;
        err = -1;
        break;
    case 2:
        code = 9;
        err = -2;
        break;
    case 3:
        code = 6;
        err = -10;
        break;
    case 4:
        code = 6;
        err = -20;
        break;
    }
    ctx = data_02120454.p;
    switch (ctx->state) {
    case 1:
        err -= 61000;
        func_020909c0(code, err);
        break;
    case 2:
        err -= 61000;
        if (ctx->unk94 < 1) {
            func_020909c0(code, err);
        }
        break;
    case 4:
        err -= 81000;
        func_02093f80(code, err);
        break;
    default:
        err -= 91000;
        break;
    }
    func_0208fc00(code, err);
    return res;
}

#pragma thumb reset
