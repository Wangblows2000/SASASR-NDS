#include <nitro/types.h>

extern u8 SOCLiCommandPacketQueue[];
s32 OS_SendMessage(void *list, void *p, s32 flag);
void SOCLi_FreeCommandPacket(void *p);

#pragma thumb on

s32 SOCLi_SendCommandPacket(void *list, s8 *p) {
    s32 r = OS_SendMessage(list, p, (p == NULL || (p[0xd] & 1)) ? 1 : 0);
    if (r == 0) {
        SOCLi_FreeCommandPacket(p);
    }
    if (r != 0) {
        return 0;
    }
    return -42;
}

#pragma thumb reset
