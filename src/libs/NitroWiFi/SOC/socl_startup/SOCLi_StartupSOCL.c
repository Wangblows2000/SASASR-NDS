#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x20];
    void *f20;
} UnkCfg_020b6d80;

typedef struct {
    u8 pad0[0xc];
    u32 fc;
} UnkState_020b6d80;

extern UnkCfg_020b6d80 *SOCLiConfigPtr;
extern u8 SOCLSocketParamUDPSend[];
extern UnkState_020b6d80 SOCLiYieldWait;

int SOCLi_StartupCommandPacketQueue(void *p);
u32 SOCL_CreateSocket(void *p);

int SOCLi_StartupSOCL(void) {
    int r = SOCLi_StartupCommandPacketQueue(SOCLiConfigPtr->f20);
    if (r >= 0) {
        SOCLiYieldWait.fc = SOCL_CreateSocket(SOCLSocketParamUDPSend);
    }
    return r;
}

#pragma thumb reset
