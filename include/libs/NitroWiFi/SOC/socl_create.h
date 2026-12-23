#ifndef LIBS_NITROWIFI_SOC_SOCL_CREATE_H
#define LIBS_NITROWIFI_SOC_SOCL_CREATE_H

#include <nitro/types.h>
#include "base.h"

typedef struct SOCLPipeParam SOCLPipeParam;
typedef struct SOCLSocket SOCLSocket;
typedef struct SOCLSocketParam SOCLSocketParam;
typedef struct UnkStruct_021136cc_SOCL_CreateSocket UnkStruct_021136cc_SOCL_CreateSocket;
typedef struct UnkStruct_Msg_SOCLi_CreateSocketCallBack UnkStruct_Msg_SOCLi_CreateSocketCallBack;
typedef struct W68BufA W68BufA;
typedef struct W68BufB W68BufB;
typedef struct W68If W68If;

struct SOCLPipeParam {
    /* 000 */ u16 stackSize;
    /* 002 */ u8 priority;
    /* 003 */ u8 queueLength;
};

struct SOCLSocketParam {
    /* 000 */ s8 type;  /* SOCLSocketType */
    /* 001 */ s8 isBlocking;
    /* 002 */ u16 rcvBufSize;  /* 0: no receive pipe */
    /* 004 */ u16 consumeThreshold;
    /* 006 */ u16 sndBufSize;  /* 0: uses the pipe of SOCLiUDPSendSocket */
    /* 008 */ u16 rcvBuf2Size;  /* buffer at soc+5c */
    /* 00a */ u16 sndBuf2Size;  /* buffer at soc+64 */
    /* 00c */ u16 ringSize;  /* send ring */
    /* 00e */ u16 udpBufMax;  /* limit of waiting UDP data */
    /* 010 */ SOCLPipeParam rcvPipe;
    /* 014 */ SOCLPipeParam sndPipe;
};

struct UnkStruct_021136cc_SOCL_CreateSocket {
    u8 pad[0x18];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
};

struct UnkStruct_Msg_SOCLi_CreateSocketCallBack {
    void *func;
    SOCLSocket *sock;
};

struct W68BufA {
    u8 pad0[0xfc];
    u16 ffc;
    u8 padfe[0x10a - 0xfe];
    u16 f10a;
    u32 f10c;
    u32 f110;
    u8 data[4];
};

struct W68BufB {
    u8 pad0[0xf8];
    u8 ff8[0xc];
    u32 f104;
    u32 f108;
    void *f10c;
    u8 data[4];
};

struct W68If {
    u8 pad0[0x48];
    u8 f48[0xc];
    u8 f54[8];
    u8 f5c[8];
    u8 f64[0x3c];
    W68BufA *fa0;
    W68BufB *fa4;
    u8 pada8[6];
    s8 fae;
    s8 faf;
    u8 padb0[0xc];
    u8 bufs[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkStruct_021136cc_SOCL_CreateSocket *SOCLiConfigPtr;

int SOCL_CreateSocket(void *cfg);
s32 SOCLi_CreateSocketCallBack(UnkStruct_Msg_SOCLi_CreateSocketCallBack *msg);
void *SOCLi_StartupSocket(void *cfg);
s32 SOCLi_GetSizeSocket(SOCLSocketParam *cfg);
s32 SOCLi_GetSizeCommandPipe(u8 *p0);
u8 *SOCLi_InitSocket(W68If *o, const SOCLSocketParam *c);
s32 SOCLi_InitSocketBuffer(s32 p0, u8 *p1, s32 p2);
s32 SOCLi_InitCommandPipe(s32 p0, s32 p1, u8 *p2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_CREATE_H */
