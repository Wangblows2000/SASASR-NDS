#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[0x20]; } UnkStruct_020ada84_k;
typedef struct { u8 pad0[0x20]; s32 unk20; } UnkStruct_020ada84_ctx;
typedef struct {
    s32 unk0;
    u16 unk4;
    u8 pad6[2];
    UnkStruct_020ada84_ctx *ctx;
    s32 state;
    u8 pad10[0x68 - 0x10];
    UnkStruct_020ada84_k key;
    u8 pad88[4];
    s32 start;    /* 0x8c */
} UnkStruct_020ada84;

BOOL func_020ad804(UnkStruct_020ada84 *);
BOOL func_020accd0(const u8 *, UnkStruct_020ada84_k *);
BOOL func_020aeaf4(UnkStruct_020ada84 *);
void func_020ad468(UnkStruct_020ada84 *);
s32 func_0209c198(void);
BOOL func_020acde4(UnkStruct_020ada84_ctx *, UnkStruct_020ada84 *, s32, u16, s32, const u8 *, s32);

BOOL func_020ada84(UnkStruct_020ada84 *o, const u8 *data, s32 len) {
    if (o->state != 3) return func_020ad804(o) ? TRUE : FALSE;
    if (len < 0x20) return func_020ad804(o) ? TRUE : FALSE;
    if (!func_020accd0(data, &o->key)) return func_020ad804(o) ? TRUE : FALSE;
    if (o->ctx->unk20 == 0) {
        if (!func_020aeaf4(o)) return FALSE;
        func_020ad468(o);
        return TRUE;
    }
    o->state = 4;
    return func_020acde4(o->ctx, o, o->unk0, o->unk4, func_0209c198() - o->start, data + 0x20, len - 0x20) ? TRUE : FALSE;
}

#pragma thumb reset
