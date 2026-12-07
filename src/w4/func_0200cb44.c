#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0200cb44_Sub {
    u8 unk0[0x114];
    u32 unk114;
} UnkStruct_0200cb44_Sub;

typedef struct UnkStruct_0200cb44_Ctx {
    u8 unk0[0x764];
    UnkStruct_0200cb44_Sub *sub;
    u8 unk768[0x3f0];
    s32 dist;
} UnkStruct_0200cb44_Ctx;

typedef struct UnkStruct_0200cb44 {
    u32 unk0;
    s32 state;
    u32 unk8;
    UnkStruct_0200cb44_Ctx *ctx;
} UnkStruct_0200cb44;

extern UnkStruct_0200cb44 **data_02114600;

s32 func_0200cb44(UnkStruct_0200cb44 **pa, UnkStruct_0200cb44 **pb) {
    UnkStruct_0200cb44 *a = *pa;
    UnkStruct_0200cb44 *b = *pb;
    s32 db;
    s32 da;
    s32 ref;

    if ((a->state == 1 || a->state == 2) && a->ctx->sub->unk114 != 0) {
        return -1;
    }
    if ((b->state == 1 || b->state == 2) && b->ctx->sub->unk114 != 0) {
        return 1;
    }
    if (a->state == 7) {
        return -1;
    }
    if (b->state == 7) {
        return 1;
    }
    da = 0;
    ref = (*data_02114600)->ctx->dist;
    db = 0;
    if (a->state == 2) {
        da = a->ctx->dist - ref;
    }
    if (b->state == 2) {
        db = b->ctx->dist - ref;
    }
    if (da < 0) {
        da = -da;
    }
    if (db < 0) {
        db = -db;
    }
    if (da > db) {
        return 1;
    }
    if (da == db) {
        if (a > b) {
            return 1;
        }
        return -1;
    }
    return -1;
}

#pragma thumb reset
