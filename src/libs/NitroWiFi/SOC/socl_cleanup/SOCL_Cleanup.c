#include <nitro/types.h>

typedef struct {
    u8 pad[0x1c];
    void (*free)(void *p);
    u8 pad2[8];
    s32 f28;
} UnkStruct_021136cc;

typedef struct {
    u8 pad[0x1c];
    void *buf;
} UnkStruct_02121be0;

extern UnkStruct_021136cc *SOCLiConfigPtr;
extern UnkStruct_02121be0 SOCLiCPSConfig;
extern void *SOCLiRequestedIP;
extern void *CPSMyIp;
s32 SOCL_CalmDown(void);
void OS_Sleep(u32 ms);
s32 SOCLi_CleanupCommandPacketQueue(void);
void SOCLi_CleanupCPS(void);
void SOCLi_InitSocketCount(void);

#pragma thumb on

s32 SOCL_Cleanup(void) {
    s32 r;

    if (SOCLiRequestedIP == NULL) {
        SOCLiRequestedIP = CPSMyIp;
    }
    r = SOCL_CalmDown();
    while (r == -26) {
        OS_Sleep(100);
        r = SOCL_CalmDown();
    }
    r = SOCLi_CleanupCommandPacketQueue();
    if (r >= 0) {
        SOCLi_CleanupCPS();
        if (SOCLiConfigPtr->f28 == 0) {
            SOCLiConfigPtr->free(SOCLiCPSConfig.buf);
        }
        SOCLiConfigPtr = NULL;
        SOCLi_InitSocketCount();
    }
    return r;
}

#pragma thumb reset
