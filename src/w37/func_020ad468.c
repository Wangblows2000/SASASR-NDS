#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 listc; s32 list10; } UnkStruct_020ad468_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ad468_ctx *ctx; s32 state; } UnkStruct_020ad468;

void func_0209b1f4(s32, void *);
void func_0209ae78(s32, void *);

void func_020ad468(UnkStruct_020ad468 *o) {
    if (o->state != 7) {
        o->state = 7;
        func_0209b1f4(o->ctx->listc, &o);
        func_0209ae78(o->ctx->list10, &o);
    }
}

#pragma thumb reset
