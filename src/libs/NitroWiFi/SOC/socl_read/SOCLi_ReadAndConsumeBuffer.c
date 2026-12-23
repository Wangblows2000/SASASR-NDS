#include <nitro/types.h>

typedef struct {
    u8 pad[0xfe];
    s8 noBlock;
} UnkStruct_SockCtx;

typedef struct {
    u8 pad[0xa0];
    UnkStruct_SockCtx *ctx;
    u8 pad2[0xb];
    s8 type;
} UnkStruct_Sock;

s32 SOCLi_ReadUdpBuffer(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4, s32 a5);
s32 SOCLi_ReadBuffer(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4, s32 a5);
void SOCLi_ConsumeBuffer(UnkStruct_Sock *s);

#pragma thumb on

s32 SOCLi_ReadAndConsumeBuffer(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4, s32 a5, s32 flags) {
    UnkStruct_SockCtx *ctx = s->ctx;
    BOOL use = ((flags & 2) && ctx != NULL) ? TRUE : FALSE;
    s8 saved;
    s32 ret;

    if (use) {
        saved = ctx->noBlock;
        ctx->noBlock = 1;
    }
    if (s->type == 1) {
        ret = SOCLi_ReadUdpBuffer(s, buf, len, a3, a4, a5);
    } else {
        ret = SOCLi_ReadBuffer(s, buf, len, a3, a4, a5);
        if (ret >= 0) {
            SOCLi_ConsumeBuffer(s);
        }
    }
    if (use) {
        ctx->noBlock = saved;
    }
    return ret;
}

#pragma thumb reset
