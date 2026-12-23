#include <nitro/types.h>

typedef struct {
    u8 pad[0x54];
    s32 mtu;
} UnkStruct_If;

typedef struct {
    u8 pad[0x10c];
    UnkStruct_If *ifp;
} UnkStruct_SockCtx;

typedef struct {
    u8 pad[0xa4];
    UnkStruct_SockCtx *ctx;
    u8 pad2[7];
    s8 type;
} UnkStruct_Sock;

s32 SOCLi_AllocWriteBuffer(UnkStruct_Sock *s, s32 len, s32 min, u32 *outPort, s32 flags);
s32 SOCLi_ExecWriteCommand(UnkStruct_Sock *s, u8 *buf, s32 len, u32 port, s32 a3, s32 a4, s32 flags);

#pragma thumb on

s32 SOCLi_WriteBuffer(UnkStruct_Sock *s, u8 *buf, s32 len, u16 a3, s32 a4, s32 flags) {
    s32 mtu;
    u32 port;
    s32 total;
    s32 chunk;
    BOOL block;
    s32 n;

    total = 0;
    mtu = s->ctx->ifp->mtu;

    if (s->type == 1) {
        mtu -= 42;
        if (len > mtu) {
            return -35;
        }
        chunk = len;
    } else {
        mtu -= 54;
        chunk = len <= mtu ? len : mtu;
    }
    while (len > 0) {
        block = flags & 1;
        n = SOCLi_AllocWriteBuffer(s, len, chunk, &port, flags);
        if (n > 0) {
            if (SOCLi_ExecWriteCommand(s, buf, n, port, a3, a4, flags) <= 0) {
                return -6;
            }
            buf += n;
            len -= n;
            total += n;
        }
        if (!block) {
            if (n <= 0) {
                return -6;
            }
            break;
        }
    }
    return total;
}

#pragma thumb reset
