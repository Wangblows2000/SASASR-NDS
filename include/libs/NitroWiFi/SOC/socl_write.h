#ifndef LIBS_NITROWIFI_SOC_SOCL_WRITE_H
#define LIBS_NITROWIFI_SOC_SOCL_WRITE_H

#include <nitro/types.h>
#include "base.h"

typedef struct SOCLSocket SOCLSocket;
typedef struct UnkStruct_If UnkStruct_If;
typedef struct UnkStruct_SockCtx_SOCLi_WriteBuffer UnkStruct_SockCtx_SOCLi_WriteBuffer;
typedef struct UnkStruct_Sock_SOCLi_WriteBuffer UnkStruct_Sock_SOCLi_WriteBuffer;
typedef struct W68SendMsg9 W68SendMsg9;

#define SOCL_FLAG_OPEN        0x01  /* set by the create command */
#define SOCL_FLAG_CONNECTING  0x02  /* bind or connect was queued */
#define SOCL_FLAG_CONNECTED   0x04  /* bind or connect succeeded */
#define SOCL_FLAG_SHUTDOWN    0x08
#define SOCL_FLAG_CLOSING     0x10
#define SOCL_FLAG_CLOSED      0x20  /* close command done */
#define SOCL_FLAG_REFUSED     0x40  /* connect failed, result in lastResult */
#define SOCL_FLAG_BROKEN      0x80  /* CPS_SocWrite failed */

struct UnkStruct_If {
    u8 pad[0x54];
    s32 mtu;
};

struct UnkStruct_SockCtx_SOCLi_WriteBuffer {
    u8 pad[0x10c];
    UnkStruct_If *ifp;
};

struct UnkStruct_Sock_SOCLi_WriteBuffer {
    u8 pad[0xa4];
    UnkStruct_SockCtx_SOCLi_WriteBuffer *ctx;
    u8 pad2[7];
    s8 type;
};

struct W68SendMsg9 {
    u32 f0;
    SOCLSocket *s;
    u8 pad8[0x20 - 8];
    u16 f20;
    u8 pad22[2];
    u16 f24;
    u16 f26;
    u32 f28;
};

#ifdef __cplusplus
extern "C" {
#endif

int SOCL_WriteTo(SOCLSocket *s, const void *buf, int len, u16 port, int a4, int flags);
s32 SOCLi_WriteBuffer(UnkStruct_Sock_SOCLi_WriteBuffer *s, u8 *buf, s32 len, u16 a3, s32 a4, s32 flags);
s32 SOCLi_AllocWriteBuffer(SOCLSocket *s, s32 len, s32 min, u32 *outPort, s32 flags);
s32 SOCLi_GetWriteBufferFreeSize(SOCLSocket *p);
int SOCLi_ExecWriteCommand(SOCLSocket *s, const u8 *buf, int len, int off, u16 port, u32 addr, int flags);
int SOCLi_WriteCallBack(W68SendMsg9 *m);
s32 SOCLi_GetOptimumSendBufLen(s32 size);
s32 SOCLi_MemCpy(s32 p0, s32 p1, u8 *p2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_WRITE_H */
