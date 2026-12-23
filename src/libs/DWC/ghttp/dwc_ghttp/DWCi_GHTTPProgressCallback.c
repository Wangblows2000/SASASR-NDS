#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    void (*cb)(u32, u32, u32, u32, u32, u32);
} UnkStruct_0208ec8c;

void DWCi_GHTTPProgressCallback(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, UnkStruct_0208ec8c *ctx) {
    void (*cb)(u32, u32, u32, u32, u32, u32) = ctx->cb;
    if (cb) {
        cb(a1, a2, a3, s0, s1, ctx->unk0);
    }
}

#pragma thumb reset
