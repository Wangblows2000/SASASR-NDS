#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x44]; s32 hdrLen; } UnkStruct_020ae870_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ae870_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; } UnkStruct_020ae870;

BOOL func_020ae558(UnkStruct_020ae870 *, s32, s32, BOOL *);
void func_020acd44(void *, const void *, s32);
BOOL func_020ae614(UnkStruct_020ae870 *);

BOOL func_020ae870(UnkStruct_020ae870 *o) {
    BOOL dropped;
    if (!func_020ae558(o, 7, o->ctx->hdrLen + 7, &dropped)) return FALSE;
    if (dropped) return TRUE;
    return func_020ae614(o) ? TRUE : FALSE;
}

#pragma thumb reset
