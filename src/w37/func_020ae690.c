#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x44]; s32 hdrLen; } UnkStruct_020ae690_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ae690_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x14]; } UnkStruct_020ae690;

BOOL func_020ae558(UnkStruct_020ae690 *, s32, s32, BOOL *);
void func_020acd44(void *, const void *, s32);
BOOL func_020ae614(UnkStruct_020ae690 *);

BOOL func_020ae690(UnkStruct_020ae690 *o, const void *key) {
    BOOL dropped;
    BOOL r = TRUE;
    if (!func_020ae558(o, 1, o->ctx->hdrLen + 0x27, &dropped)) return FALSE;
    if (dropped) return r;
    func_020acd44(o->buf, key, 0x20);
    if (!func_020ae614(o)) r = FALSE;
    return r;
}

#pragma thumb reset
