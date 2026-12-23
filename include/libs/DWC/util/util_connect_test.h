#ifndef LIBS_DWC_UTIL_UTIL_CONNECT_TEST_H
#define LIBS_DWC_UTIL_UTIL_CONNECT_TEST_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkParam_020fdd04 UnkParam_020fdd04;

struct UnkParam_020fdd04 {
    u8 pad0[0xa];
    u8 fa;
    u8 padb[0x14 - 0xb];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkParam_020fdd04 kAcConfig_util_connect_test;
extern u8 data_0210e178[];
extern u8 data_0210e190[];
extern u8 data_0210e1a8[];
extern u8 sIsConnected_util_connect_test;

void DWCUtilConnectTest_Init(void);
void DWCUtilConnectTest_LoadGraphics(void);
void DWCUtilConnectTest_StartConnect(void);
void DWCUtilConnectTest_StartFadeIn(void);
void DWCUtilConnectTest_WaitFadeIn(void);
void DWCUtilConnectTest_Main(void);
void DWCUtilConnectTest_unk_02087424(void);
void DWCUtilConnectTest_unk_02087428(void);
void DWCUtilConnectTest_unk_0208742c(void);
void DWCUtilConnectTest_StartFadeOut(void);
void DWCUtilConnectTest_WaitFadeOut(void);
void DWCUtilConnectTest_WaitCleanup(void);
void DWCUtilConnectTest_ProcessConnect(void *cb);
void DWCUtilConnectTest_Alloc(s32 p0, s32 p1);
void DWCUtilConnectTest_Free(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_CONNECT_TEST_H */
