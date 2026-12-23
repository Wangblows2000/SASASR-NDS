#ifndef LIBS_NITROWIFI_SOC_SOCL_COMMAND_H
#define LIBS_NITROWIFI_SOC_SOCL_COMMAND_H

#include <nitro/types.h>
#include "base.h"

typedef struct OSMessageQueue OSMessageQueue;
typedef struct UnkStruct_020b7044 UnkStruct_020b7044;

struct UnkStruct_020b7044 {
    u8 pad[8];
    OSMessageQueue *queue;
    u8 pad2;
    s8 flag;
};

#ifdef __cplusplus
extern "C" {
#endif

extern void *SOCLiCommandPackets;
extern u8 SOCLiCommandPacketQueue[];

s32 SOCLi_StartupCommandPacketQueue(s32 n);
s32 SOCLi_CleanupCommandPacketQueue(void);
u32 SOCLi_AllocCommandPacket(s32 flags);
void SOCLi_CreateCommandPacket(s32 p0, s32 p1, s32 p2);
void SOCLi_FreeCommandPacket(s32 p0);
s32 SOCLi_GetCtrlPipe(s32 p0);
s32 SOCLi_SendCommandPacket(void *list, s8 *p);
void SOCLi_SendCommandPacketToCtrlPipe(s32 p0, s32 p1);
s32 SOCLi_ExecCommandPacket(void *list, UnkStruct_020b7044 *p);
void SOCLi_ExecCommandPacketInRecvPipe(s32 p0);
void SOCLi_ExecCommandPacketInSendPipe(s32 p0);
void SOCLi_ExecCommandPacketInCtrlPipe(s32 p0, s32 p1);
void SOCLi_CommandPacketHandler(void *queue);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_COMMAND_H */
