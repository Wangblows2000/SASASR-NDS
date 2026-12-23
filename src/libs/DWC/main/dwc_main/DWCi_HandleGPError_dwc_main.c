#include <nitro/types.h>
#include <w32/ctx.h>

#pragma thumb on

void DWCi_StopLogin(s32 code, s32 err);
void DWCi_StopMatchingWithError(s32 code, s32 err);
void DWCi_StopFriendProcess(s32 code, s32 err);

s32 DWCi_HandleGPError_dwc_main(s32 res) {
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
    ctx = sWork_dwc_main.p;
    switch (ctx->state) {
    case 1:
        err -= 61000;
        DWCi_StopLogin(code, err);
        break;
    case 2:
        err -= 61000;
        if (ctx->unk94 < 1) {
            DWCi_StopLogin(code, err);
        }
        break;
    case 4:
        err -= 81000;
        DWCi_StopMatchingWithError(code, err);
        break;
    default:
        err -= 91000;
        break;
    }
    DWCi_StopFriendProcess(code, err);
    return res;
}

#pragma thumb reset
