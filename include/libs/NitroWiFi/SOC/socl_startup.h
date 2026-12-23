#ifndef LIBS_NITROWIFI_SOC_SOCL_STARTUP_H
#define LIBS_NITROWIFI_SOC_SOCL_STARTUP_H

#include <nitro/types.h>
#include "base.h"

typedef struct SOCLConfig SOCLConfig;

struct SOCLConfig {
    /* 000 */ BOOL useDhcp;
    /* 004 */ u32 hostAddr;
    /* 008 */ u32 netmask;
    /* 00c */ u32 router;
    /* 010 */ u32 dns1;
    /* 014 */ u32 dns2;
    /* 018 */ void *(*alloc)(u32 size);  /* AllocFunc_SOCL */
    /* 01c */ void (*free)(void *p);  /* FreeFunc_SOCL */
    /* 020 */ u32 unk_20;  /* 0x40; number of command packets? decide in seg48 */
    /* 024 */ u32 cpsBufferSize;  /* 0 = default */
    /* 028 */ void *cpsBuffer;  /* 0 = allocated by SOCL */
    /* 02c */ u32 threadPriority;  /* 0 = 11 */
    /* 030 */ u32 mtu;  /* 0 = 576, kept in 576..1500; also symbol 02121ccc */
    /* 034 */ u32 rwin;  /* 0 = 0x10c0 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 SOCLSocketParamUDPSend[];

int SOCL_Startup(void *x);
int SOCLi_StartupSOCL(void);
void SOCLi_StartupCPS(void);
s32 SOCLi_SetMyIP(void);
s32 SOCLi_DhcpTimeout(void);
s32 SOCL_LinkIsOn(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_STARTUP_H */
