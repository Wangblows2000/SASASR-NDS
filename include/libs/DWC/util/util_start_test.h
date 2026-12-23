#ifndef LIBS_DWC_UTIL_UTIL_START_TEST_H
#define LIBS_DWC_UTIL_UTIL_START_TEST_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_020fdd18 UnkStruct_020fdd18;

struct UnkStruct_020fdd18 { u32 v[3]; };

#ifdef __cplusplus
extern "C" {
#endif

extern const UnkStruct_020fdd18 kMessageIds_util_start_test;
extern u8 data_0210e1d0[];

void DWCUtilStartTest_Init(void);
void DWCUtilStartTest_LoadGraphics(void);
void DWCUtilStartTest_StartFadeIn(void);
void DWCUtilStartTest_WaitFadeIn(void);
void DWCUtilStartTest_Main(void);
void DWCUtilStartTest_unk_02087830(void);
void DWCUtilStartTest_unk_02087834(void);
void DWCUtilStartTest_WaitMessageClosed(void);
void DWCUtilStartTest_WaitFadeOut(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_START_TEST_H */
