#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; s32 mode; s32 hdrLen; } UnkStruct_020ae8b0_ctx;
typedef struct {
    u8 pad0[8];
    UnkStruct_020ae8b0_ctx *ctx;
    u8 padc[0x50 - 0xc];
    u8 *bufBase;   /* 0x50 */
    s32 unk54;
    s32 bufPos;    /* 0x58 */
} UnkStruct_020ae8b0;

extern u8 data_02111720[];
s32 func_020e1324(const void *, const void *, s32);
BOOL func_020ad2cc(UnkStruct_020ae8b0 *, const u8 *, s32);
s32 func_020acd14(void *);
void func_020acd44(void *, const void *, s32);
void func_020acd7c(void *, s32, s32);

BOOL func_020ae8b0(UnkStruct_020ae8b0 *o, const u8 *data, s32 len) {
    s32 pos;
    u8 *base;
    s32 need;
    if (len < 2 || func_020e1324(data + o->ctx->hdrLen, data_02111720, 2) != 0) {
        if (!func_020ad2cc(o, data, len)) return FALSE;
        return TRUE;
    }
    need = len + 2;
    if (func_020acd14(&o->bufBase) < need) return TRUE;
    base = o->bufBase;
    pos = o->bufPos;
    if (o->ctx->mode == 2) {
        func_020acd44(&o->bufBase, data, 2);
    }
    func_020acd44(&o->bufBase, data_02111720, 2);
    func_020acd44(&o->bufBase, data + o->ctx->hdrLen, len - o->ctx->hdrLen);
    if (!func_020ad2cc(o, base + pos, need)) return FALSE;
    func_020acd7c(&o->bufBase, -1, need);
    return TRUE;
}

#pragma thumb reset
