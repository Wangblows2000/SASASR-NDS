#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    void (*cb)(u32, u32, u32, u32);
    u32 unk8;
    s32 unkC;
    u32 unk10;
} UnkStruct_0208ec38;
void func_0208ede8(u32);
void func_020758ec(u32, u32, u32);
void func_0208eef0(UnkStruct_0208ec38 *);

BOOL func_0208ec38(u32 a0, u32 err, u32 a2, u32 a3, UnkStruct_0208ec38 *ctx) {
    void (*cb)(u32, u32, u32, u32) = ctx->cb;
    s32 done = ctx->unkC;
    if (cb) {
        if (err == 0) {
            cb(a2, a3, err, ctx->unk0);
        } else {
            func_0208ede8(err);
            cb(0, 0, err, ctx->unk0);
        }
    }
    if (err != 0 || done == 1) {
        if (ctx->unk10) {
            func_020758ec(4, ctx->unk10, 0);
        } else {
            done = 1;
        }
    }
    func_0208eef0(ctx);
    return done != 0 ? TRUE : FALSE;
}

#pragma thumb reset
