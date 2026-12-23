#include <nitro/types.h>

typedef struct {
    u8 pad[0x18];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
} UnkStruct_021136cc;

extern UnkStruct_021136cc *SOCLiConfigPtr;
extern u8 SOCLiCommandPacketQueue[];
extern void *SOCLiCommandPackets;
void OS_InitMessageQueue(void *list, void *buf, s32 n);
void SOCLi_FreeCommandPacket(void *p);

#pragma thumb on

s32 SOCLi_StartupCommandPacketQueue(s32 n) {
    u32 tabSize = (n * 4 + 3) & ~3;
    u32 elemSize = (n * 0x2c + 3) & ~3;
    u8 *buf;
    u8 *p;

    buf = SOCLiConfigPtr->alloc(elemSize + tabSize);
    if (buf == NULL) {
        return -1;
    }
    OS_InitMessageQueue(SOCLiCommandPacketQueue, buf, n);
    p = buf + tabSize;
    while (n > 0) {
        SOCLi_FreeCommandPacket(p);
        n--;
        p += 0x2c;
    }
    SOCLiCommandPackets = buf;
    return 0;
}

#pragma thumb reset
