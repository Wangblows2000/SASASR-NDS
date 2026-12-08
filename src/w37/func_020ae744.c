#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x44]; s32 hdrLen; } UnkStruct_020ae744_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ae744_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; } UnkStruct_020ae744;

BOOL func_020ae558(UnkStruct_020ae744 *, s32, s32, BOOL *);
void func_020acd44(void *, const void *, s32);
BOOL func_020ae614(UnkStruct_020ae744 *);

BOOL func_020ae744(UnkStruct_020ae744 *o, const void *key, const void *data, s32 len) {
    BOOL dropped;
    if (!func_020ae558(o, 3, len + 0x27 + o->ctx->hdrLen, &dropped)) return FALSE;
    if (dropped) return TRUE;
    func_020acd44(o->buf, key, 0x20);
    func_020acd44(o->buf, data, len);
    return func_020ae614(o) ? TRUE : FALSE;
}

#pragma thumb reset
