#ifndef LIBS_NITROWIFI_SOC_SOC_H
#define LIBS_NITROWIFI_SOC_SOC_H

#include <nitro/types.h>
#include "base.h"

typedef struct HOSTENT HOSTENT;
typedef struct SOCSockAddrIn SOCSockAddrIn;
typedef struct UnkStruct_02121c4c UnkStruct_02121c4c;
typedef struct UnkStruct_InAddr UnkStruct_InAddr;
typedef struct UnkStruct_PollFd UnkStruct_PollFd;
typedef struct UnkStruct_SockAddr UnkStruct_SockAddr;
typedef struct UnkStruct_Sock_SOC_Fcntl UnkStruct_Sock_SOC_Fcntl;
typedef struct UnkStruct_Sock_SOC_GetSockName UnkStruct_Sock_SOC_GetSockName;
typedef struct W68NetCfg W68NetCfg;
typedef struct W68Pair W68Pair;

struct HOSTENT {
    /* 000 */ char *name;  /* "localhost" in getlocalhost */
    /* 004 */ char **aliases;
    /* 008 */ s16 addrtype;  /* AF_INET */
    /* 00a */ s16 length;  /* 4 */
    /* 00c */ u8 **addrList;  /* NULL terminated */
};

struct UnkStruct_SockAddr {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
};

struct UnkStruct_Sock_SOC_Fcntl {
    u8 pad[0xae];
    s8 blocking;
};

struct UnkStruct_02121c4c {
    u32 addr;
    u8 pad[0x14];
    u8 *addrList[2];
    HOSTENT host;
};

struct UnkStruct_Sock_SOC_GetSockName {
    u8 pad[0xb0];
    u16 port;
};

struct UnkStruct_InAddr {
    u32 addr;
};

struct UnkStruct_PollFd {
    s32 fd;
    s16 events;
    s16 revents;
};

struct W68NetCfg {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u8 pad24[8];
    u32 f2c;
    u32 f30;
};

struct W68Pair {
    u32 f0;
    u32 f4;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 SOCLSocketParamUDP[];
extern u8 SOCLSocketParamTCP[];
extern const char data_02113720[];
extern UnkStruct_02121c4c data_02121c4c;
extern char sInetNtoABuffer_soc[16];
extern u8 sSOCLConfig_soc[];
extern W68Pair data_02121ccc;
extern char sHostName_soc[257];

void SOC_Socket(s32 p0, s32 p1);
s32 SOC_Bind(void *s, const UnkStruct_SockAddr *sa);
s32 SOC_Connect(void *s, const UnkStruct_SockAddr *sa);
void SOC_Read(s32 p0, s32 p1, s32 p2, s32 p3);
s32 SOC_RecvFrom(void *s, void *buf, s32 len, s32 flags, void *sa);
void SOC_Send(s32 p0, s32 p1, s32 p2, s32 p3);
s32 SOC_SendTo(void *s, const void *buf, s32 len, s32 flags, const UnkStruct_SockAddr *sa);
void SOC_Shutdown(void);
void SOC_Close(void);
HOSTENT *SOC_GetHostByName(const char *name);
s32 SOC_GetSockName(UnkStruct_Sock_SOC_GetSockName *s, SOCSockAddrIn *sa);
u32 SOC_GetHostID(void);
s32 SOC_SetResolver(const u32 *a, const u32 *b);
s32 SOC_Fcntl(UnkStruct_Sock_SOC_Fcntl *s, s32 cmd, s32 arg);
void *AllocFunc_SOCL(u32 size);
void FreeFunc_SOCL(s32 p0);
void SOC_Startup(const W68NetCfg *c);
void SOC_Cleanup(void);
char *SOC_InetNtoA(UnkStruct_InAddr in);
BOOL SOC_InetAtoN(const char *name, u32 *out);
char *SOC_InetNtoP(s32 af, const void *src, char *dst, u32 size);
void SOC_U32to4U8(s32 p0, u8 *p1);
s32 SOC_Poll(UnkStruct_PollFd *fds, u32 nfds, s64 timeout);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOC_H */
