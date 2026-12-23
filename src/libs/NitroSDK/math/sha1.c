#include <nitro/types.h>
#include "libs/NitroSDK/math/sha1.h"
#include "libs/NitroSDK/math/sha1_arm4.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkStruct_020d06d8_sub UnkStruct_020d06d8_sub;

struct UnkStruct_020d06d8_sub { u8 pad[0x18]; u32 a; u8 pad2[0x1c]; u32 b; };

#pragma thumb on
void MATHi_SHA1ProcessBlockForOverlay(MATHSHA1Context *o) {
    u32 a;
    u32 b;
    UnkStruct_020d06d8_sub *s;
    s = &(*(UnkStruct_020d06d8_sub *)&o->block);
    a = s->a;
    b = s->b;
    s->a = 0;
    s->b = 0;
    DGTi_hash2_arm4_small((u32 *)o);
    s->a = a;
    s->b = b;
}

void MATHi_SHA1Fill(MATHSHA1Context *ctx, s32 c, u32 n) {
    while (n != 0) {
        u32 k = 64 - ctx->blockIndex;
        if (k > n) {
            k = n;
        }
        ((void (*)(void *, s32, u32))MI_CpuFill8)(ctx->block + ctx->blockIndex, c, k);
        n -= k;
        ctx->blockIndex += k;
        if (ctx->blockIndex >= 64) {
            sProcessBlockFunc_sha1(ctx);
            ctx->blockIndex = 0;
            if (++ctx->blocksLow == 0) {
                ++ctx->blocksHigh;
            }
        }
    }
}

#pragma thumb reset

