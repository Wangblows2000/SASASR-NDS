#include <nitro/types.h>

typedef struct {
    u8 pad[8];
    u8 state;
    u8 pad9;
    u16 port;
    u8 padc[0xc];
    u16 port2;
    u8 pad1a[2];
    u32 addr;
    u8 pad20[0x2c];
    u8 *buf;
    s32 len;
} UnkStruct_RecvInfo;

typedef struct {
    u8 pad[0xc4];
    UnkStruct_RecvInfo *info;
    u8 pad2[0x30];
    s32 offset;
} UnkStruct_SockCtx;

typedef struct {
    u8 pad[0xa0];
    UnkStruct_SockCtx *ctx;
} UnkStruct_Sock;

#pragma thumb on

u8 *SOCLi_ReadCPSBuffer(UnkStruct_Sock *s, s32 *outLen, u16 *outPort, u16 *outPort2, u32 *outAddr) {
    UnkStruct_SockCtx *ctx = s->ctx;
    UnkStruct_RecvInfo *info = ctx->info;
    s32 off = ctx->offset;
    s32 n = info->len - off;

    if (n >= 0) {
        *outPort = info->port;
        *outPort2 = info->port2;
        *outAddr = info->addr;
        *outLen = n;
        if (n == 0 && info->state != 4) {
            return NULL;
        }
    } else {
        *outLen = -1;
        return NULL;
    }
    return info->buf + off;
}

#pragma thumb reset
