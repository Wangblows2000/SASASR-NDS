#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 listc; s32 list10; } UnkStruct_020ad468_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ad468_ctx *ctx; s32 state; } UnkStruct_020ad468;

void TableRemove(s32, void *);
void ArrayAppend(s32, void *);

void gti2ConnectionClosed(UnkStruct_020ad468 *o) {
    if (o->state != 7) {
        o->state = 7;
        TableRemove(o->ctx->listc, &o);
        ArrayAppend(o->ctx->list10, &o);
    }
}

#pragma thumb reset
