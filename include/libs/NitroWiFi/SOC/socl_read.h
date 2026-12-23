#ifndef LIBS_NITROWIFI_SOC_SOCL_READ_H
#define LIBS_NITROWIFI_SOC_SOCL_READ_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/WCM/wcm_aplist.h"

typedef struct CPSSoc CPSSoc;
typedef struct SOCLCheckCount SOCLCheckCount;
typedef struct SOCLCommandPacket SOCLCommandPacket;
typedef struct SOCLRecvPipe SOCLRecvPipe;
typedef struct SOCLSendPipe SOCLSendPipe;
typedef struct SOCLSocket SOCLSocket;

struct SOCLSocket {
    /* 000 */ CPSSoc soc;
    /* 0a0 */ SOCLRecvPipe *rcvPipe;
    /* 0a4 */ SOCLSendPipe *sndPipe;
    /* 0a8 */ s32 lastResult;  /* result of the last command */
    /* 0ac */ volatile s16 flags;  /* SOCL_FLAG_ */
    /* 0ae */ s8 isBlocking;
    /* 0af */ s8 type;  /* SOCLSocketType */
    /* 0b0 */ u16 localPort;
    /* 0b2 */ u16 remotePort;
    /* 0b4 */ u32 remoteIp;
    /* 0b8 */ SOCLSocket *next;
};

#ifdef __cplusplus
extern "C" {
#endif

extern SOCLCheckCount SOCLi_CheckCount;

int SOCLi_ReadFrom(SOCLSocket *s, void *buf, int len, int a3, int a4, int flags);
s32 SOCLi_ReadAndConsumeBuffer(SOCLSocket *s, void *buf, s32 len, s32 a3, s32 a4, s32 a5, s32 flags);
s32 SOCLi_ReadBuffer(SOCLSocket *s, void *buf, s32 len, s32 a3, s32 a4, s32 flags);
int SOCLi_CopyCPSBuffer(SOCLSocket *s, void *buf, int len, u16 *port, u32 *addr);
u8 *SOCLi_ReadCPSBuffer(SOCLSocket *s, s32 *outLen, u16 *outPort, u16 *outPort2, u32 *outAddr);
s32 SOCLi_ExecReadCommand(void *s, void *buf, s32 len, s32 a3, s32 a4);
int SOCLi_ReadCallBack(SOCLCommandPacket *m);
s32 SOCLi_ConsumeBuffer(SOCLSocket *s);
void SOCLi_ConsumeCallBack(u8 *p0);
s32 SOCLi_ConsumeCPSBuffer(s32 p0);
int SOCLi_ReadUdpBuffer(SOCLSocket *s, void *buf, int len, u16 *port, u32 *addr, int flags);
int SOCLi_UdpRecvCallback(const void *data, u32 len, SOCLSocket *s);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_READ_H */
