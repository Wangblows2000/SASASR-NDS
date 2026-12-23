#ifndef LIBS_NITROWIFI_SOC_SOCL_LIST_H
#define LIBS_NITROWIFI_SOC_SOCL_LIST_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_Sock_SOCLi_SocketGetNextPtr UnkStruct_Sock_SOCLi_SocketGetNextPtr;

struct UnkStruct_Sock_SOCLi_SocketGetNextPtr {
    u8 pad[0xb8];
    struct UnkStruct_Sock_SOCLi_SocketGetNextPtr *next;
};

#ifdef __cplusplus
extern "C" {
#endif

void SOCLi_SocketRegister(s32 p0);
void SOCLi_SocketRegisterList(u8 *p0, s32 p1);
void SOCLi_SocketRegisterTrash(s32 p0);
void SOCLi_SocketUnregister(s32 p0);
void SOCLi_SocketUnregisterList(s32 p0, s32 p1);
UnkStruct_Sock_SOCLi_SocketGetNextPtr **SOCLi_SocketGetNextPtr(UnkStruct_Sock_SOCLi_SocketGetNextPtr **p, UnkStruct_Sock_SOCLi_SocketGetNextPtr *s);
void SOCLi_SocketUnregisterTrash(s32 p0);
BOOL SOCL_SocketIsInvalid(s32 s);
s32 SOCL_SocketIsInTrash(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_LIST_H */
