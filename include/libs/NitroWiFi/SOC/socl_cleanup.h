#ifndef LIBS_NITROWIFI_SOC_SOCL_CLEANUP_H
#define LIBS_NITROWIFI_SOC_SOCL_CLEANUP_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroWiFi/CPS/network.h"

typedef struct CPSConfig CPSConfig;
typedef struct UnkStruct_Sock_SOCL_CloseAll UnkStruct_Sock_SOCL_CloseAll;

struct UnkStruct_Sock_SOCL_CloseAll {
    u8 pad[0xac];
    s16 flags;
    u8 pad2[0xa];
    struct UnkStruct_Sock_SOCL_CloseAll *next;
};

#ifdef __cplusplus
extern "C" {
#endif

extern void *SOCLiRequestedIP;
extern UnkStruct_Sock_SOCL_CloseAll *SOCLiUDPSendSocket;
extern CPSConfig SOCLiCPSConfig;
extern u8 SOCLiSocketList[];
extern u8 SOCLiSocketListTrash[];

s32 SOCL_Cleanup(void);
void SOCLi_CleanupCPS(void);
s32 SOCL_CloseAll(void);
s32 SOCL_CalmDown(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_CLEANUP_H */
