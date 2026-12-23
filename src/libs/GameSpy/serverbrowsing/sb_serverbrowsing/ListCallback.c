#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u16 f4;
    u8 pad6[0xe];
    u8 f14;
    u8 f15;
} UnkReq_020b2e6c;

typedef struct UnkCtx_020b2e6c {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x2c];
    s32 f40;
    u8 pad44[8];
    s32 f4c;
    u8 pad50[0x6a0];
    s32 f6f0;
    u8 pad6f4[0x134];
    s32 f828;
    s32 f82c;
    u32 f830;
    u16 f834;
    u8 pad836[2];
    void (*cb)(struct UnkCtx_020b2e6c *, s32, UnkReq_020b2e6c *, void *);
    void *cbArg;
} UnkCtx_020b2e6c;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[0x7c8];
    u16 f7d0;
} UnkStruct_020b2e6c;

void SBQueryEngineUpdateServer(UnkCtx_020b2e6c *ctx, UnkReq_020b2e6c *req, s32 a, s32 mode, s32 flag);
void SBQueryEngineRemoveServerFromFIFOs(UnkCtx_020b2e6c *ctx, UnkReq_020b2e6c *req);
void SBServerListDisconnect(UnkStruct_020b2e6c *c, s32 a);
s32 ArrayLength(void *list);
void SBQueryEngineSetPublicIP(UnkCtx_020b2e6c *ctx, s32 a);

void ListCallback(UnkStruct_020b2e6c *c, s32 ev, UnkReq_020b2e6c *req, UnkCtx_020b2e6c *ctx) {
    s32 mode;

    switch (ev) {
    case 0:
        ctx->cb(ctx, 0, req, ctx->cbArg);
        if ((req->f14 & 3) && (req->f14 & 0x40)) {
            break;
        }
        if (req->f14 & 0x2c) {
            break;
        }
        if (ctx->f82c != 0) {
            break;
        }
        if (req->f15 & 1) {
            if (ctx->f4c == 0 || ctx->f40 == 0) {
                mode = 1;
            } else {
                mode = 0;
            }
        } else {
            mode = 2;
        }
        if (c->f7d0 & 0x80) {
            SBQueryEngineUpdateServer(ctx, req, 0, mode, 1);
        } else {
            SBQueryEngineUpdateServer(ctx, req, 0, mode, 0);
        }
        break;
    case 1:
        if (!(req->f14 & 0x43)) {
            ctx->cb(ctx, 2, req, ctx->cbArg);
        } else {
            ctx->cb(ctx, 1, req, ctx->cbArg);
        }
        break;
    case 2:
        if (req->f14 & 0x2c) {
            SBQueryEngineRemoveServerFromFIFOs(ctx, req);
        }
        ctx->cb(ctx, 3, req, ctx->cbArg);
        break;
    case 3:
        if (ctx->f828 != 0) {
            SBServerListDisconnect(c, ctx->f828);
        }
        if (ArrayLength(c->f4) == 0 || ctx->f10 == 0) {
            ctx->cb(ctx, 4, NULL, ctx->cbArg);
        }
        break;
    case 4:
        break;
    case 5:
        ctx->cb(ctx, 5, NULL, ctx->cbArg);
        break;
    case 6:
        SBQueryEngineSetPublicIP(ctx, ctx->f6f0);
        break;
    case 7:
        break;
    }
    if (req != NULL && req->f0 == ctx->f830 && req->f4 == ctx->f834) {
        ctx->f830 = 0;
    }
}

#pragma thumb reset
