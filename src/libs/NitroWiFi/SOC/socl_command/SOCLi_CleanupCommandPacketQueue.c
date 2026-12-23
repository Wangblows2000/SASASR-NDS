#include <nitro/types.h>
#include <w40/soc.h>

typedef struct {
    void *buf;
    u8 pad[0x14];
    s32 total;
    u8 pad2[4];
    s32 freeCount;
} UnkStruct_02121c10;

extern UnkStruct_02121c10 SOCLiCommandPackets;

#pragma thumb on

s32 SOCLi_CleanupCommandPacketQueue(void) {
    if (SOCLiCommandPackets.freeCount < SOCLiCommandPackets.total) {
        return -1;
    }
    SOCLiConfigPtr->free(SOCLiCommandPackets.buf);
    SOCLiCommandPackets.buf = NULL;
    return 0;
}

#pragma thumb reset
