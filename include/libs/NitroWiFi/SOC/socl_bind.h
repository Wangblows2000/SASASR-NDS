#ifndef LIBS_NITROWIFI_SOC_SOCL_BIND_H
#define LIBS_NITROWIFI_SOC_SOCL_BIND_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct OSMessageQueue OSMessageQueue;
typedef struct OSMutex OSMutex;
typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct SOCLCommandPacket SOCLCommandPacket;
typedef struct SOCLCommandPipe SOCLCommandPipe;
typedef struct SOCLRecvPipe SOCLRecvPipe;
typedef struct SOCLSocket SOCLSocket;
typedef struct SOCLUdpPacket SOCLUdpPacket;
typedef struct W68Sock W68Sock;

struct SOCLCommandPacket {
    /* 000 */ s32 (*func)(SOCLCommandPacket *packet);
    /* 004 */ SOCLSocket *socket;
    /* 008 */ OSMessageQueue *resultQueue;  /* set while a caller waits */
    /* 00c */ s8 type;  /* socket type */
    /* 00d */ s8 flags;  /* 1 wait for the result; 3 for a blocking TCP write */
    /* 00e */ u8 pad_e[0x2];
    /* 010 */ union { struct { u16 localPort; u16 remotePort; u32 remoteIp; } bind; struct { void *buf; s32 length; u16 *port; u32 *addr; } read; struct { struct { u8 *ptr; s32 length; } part[2]; u16 endPos; u16 localPort; u16 remotePort; u32 remoteIp; } write; } arg;
};

struct SOCLCommandPipe {
    /* 000 */ OSMessageQueue queue;
    /* 020 */ OSThread thread;  /* SOCLi_CommandPacketHandler */
    /* 0e0 */ OSMutex mutex;  /* one reader or writer */
};

struct SOCLRecvPipe {
    /* 000 */ SOCLCommandPipe pipe;
    /* 0f8 */ s32 consumed;  /* bytes copied but not yet given back to CPS */
    /* 0fc */ u16 consumeThreshold;
    /* 0fe */ s8 isPeek;
    /* 0ff */ u8 pad_ff[0x1];
    /* 100 */ SOCLUdpPacket *udpTail;
    /* 104 */ SOCLUdpPacket *udpHead;
    /* 108 */ u16 udpUsed;
    /* 10a */ u16 udpMax;
    /* 10c */ OSThreadQueue udpQueue;
};

struct W68Sock {
    u8 pad0[0xa8];
    int fa8;
    volatile s16 flags;
    s8 fae;
    s8 type;
    u16 fb0;
    volatile u16 port;
    volatile u32 addr;
};

#ifdef __cplusplus
extern "C" {
#endif

extern int SOCLiResultCodeInConnecting;
extern u32 CPSNetMask;

s32 SOCL_Bind(s32 p0, s32 p1);
int SOCL_Connect(W68Sock *s, u16 port, u32 addr);
s32 SOCLi_ExecBindCommand(s32 p0);
s32 SOCLi_BindCallBack(SOCLCommandPacket *msg);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_BIND_H */
