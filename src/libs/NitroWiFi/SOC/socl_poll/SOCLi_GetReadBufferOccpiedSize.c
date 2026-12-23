#include <nitro/types.h>

typedef struct {
    u8 pad[4];
    u16 len;
} UnkStruct_Pkt;

typedef struct {
    u8 pad[0x104];
    UnkStruct_Pkt *pkt;
    u8 pad2[0xf0];
} UnkStruct_SockCtx;

typedef struct {
    u8 pad[0x50];
    s32 len;
    u8 pad2[0x4c];
    UnkStruct_SockCtx *ctx;
    u8 pad3[0xb];
    s8 type;
} UnkStruct_Sock;

#pragma thumb on

s32 SOCLi_GetReadBufferOccpiedSize(UnkStruct_Sock *s) {
    UnkStruct_SockCtx *ctx = s->ctx;
    s32 n = 0;

    if (ctx != NULL) {
        s8 t = s->type;
        if (t == 1) {
            if (ctx->pkt != NULL) {
                n = ctx->pkt->len;
            }
        } else if (t == 0 || t == 4) {
            n = s->len - *(s32 *)((u8 *)ctx + 0xf8);
        }
    }
    return n;
}

#pragma thumb reset
