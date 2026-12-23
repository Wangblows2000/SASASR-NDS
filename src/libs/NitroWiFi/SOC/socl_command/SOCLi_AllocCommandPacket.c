#include <nitro/types.h>

#pragma thumb on

extern u8 SOCLiCommandPacketQueue[];
BOOL OS_ReceiveMessage(void *queue, void *msg, s32 flags);

u32 SOCLi_AllocCommandPacket(s32 flags) {
    u32 msg;
    if (OS_ReceiveMessage(SOCLiCommandPacketQueue, &msg, flags)) {
        return msg;
    }
    return 0;
}

#pragma thumb reset
