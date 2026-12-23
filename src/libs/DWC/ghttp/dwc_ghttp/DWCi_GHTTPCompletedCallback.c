#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    void (*cb)(u32, u32, u32, u32);
    u32 unk8;
    s32 unkC;
    u32 unk10;
} UnkStruct_0208ec38;
void DWCi_HandleGHTTPError(u32);
void DWC_Free(u32, u32, u32);
void DWCi_RemoveGHTTPRequest(UnkStruct_0208ec38 *);

BOOL DWCi_GHTTPCompletedCallback(u32 a0, u32 err, u32 a2, u32 a3, UnkStruct_0208ec38 *ctx) {
    void (*cb)(u32, u32, u32, u32) = ctx->cb;
    s32 done = ctx->unkC;
    if (cb) {
        if (err == 0) {
            cb(a2, a3, err, ctx->unk0);
        } else {
            DWCi_HandleGHTTPError(err);
            cb(0, 0, err, ctx->unk0);
        }
    }
    if (err != 0 || done == 1) {
        if (ctx->unk10) {
            DWC_Free(4, ctx->unk10, 0);
        } else {
            done = 1;
        }
    }
    DWCi_RemoveGHTTPRequest(ctx);
    return done != 0 ? TRUE : FALSE;
}

#pragma thumb reset
