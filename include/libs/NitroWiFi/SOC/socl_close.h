#ifndef LIBS_NITROWIFI_SOC_SOCL_CLOSE_H
#define LIBS_NITROWIFI_SOC_SOCL_CLOSE_H

#include <nitro/types.h>
#include "base.h"

typedef struct SOCLSocket SOCLSocket;
typedef struct SOCLUdpPacket SOCLUdpPacket;
typedef struct UnkStruct_Msg_SOCLi_CloseCallBack UnkStruct_Msg_SOCLi_CloseCallBack;
typedef struct UnkStruct_Sock_SOCLi_CloseCallBack UnkStruct_Sock_SOCLi_CloseCallBack;
typedef struct W68SockCnt W68SockCnt;

struct SOCLUdpPacket {
    /* 000 */ SOCLUdpPacket *next;
    /* 004 */ u16 length;
    /* 006 */ u16 port;
    /* 008 */ u32 addr;
    /* 00c */ u8 data[4];
};

struct W68SockCnt {
    int f0;
    int f4;
};

struct UnkStruct_Sock_SOCLi_CloseCallBack {
    u8 pad[0xa0];
    void *list0;
    u8 *ctx;
    u8 pad2[4];
    volatile s16 flags;
    u8 pad3;
    s8 type;
};

struct UnkStruct_Msg_SOCLi_CloseCallBack {
    void *func;
    UnkStruct_Sock_SOCLi_CloseCallBack *sock;
};

#ifdef __cplusplus
extern "C" {
#endif

extern W68SockCnt SOCLiSocketCount;

BOOL SOCL_IsClosed(s32 s);
int SOCL_Close(int sd);
s32 SOCLi_CloseCallBack(UnkStruct_Msg_SOCLi_CloseCallBack *msg);
void SOCLi_CleanupSocket(SOCLSocket *s);
void SOCLi_FreeCommandPipe(u8 *queue);
void SOCLi_TrashSocket(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_CLOSE_H */
