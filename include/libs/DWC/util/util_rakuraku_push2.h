#ifndef LIBS_DWC_UTIL_UTIL_RAKURAKU_PUSH2_H
#define LIBS_DWC_UTIL_UTIL_RAKURAKU_PUSH2_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210e014[];
extern u8 sGoNext_util_rakuraku_push2[];

s32 DWCUtilRakuRakuPush2_IsLidClosed(void);
void DWCUtilRakuRakuPush2_Init(void);
void DWCUtilRakuRakuPush2_LoadGraphics(void);
void DWCUtilRakuRakuPush2_StartFadeIn(void);
void DWCUtilRakuRakuPush2_WaitFadeIn(void);
void DWCUtilRakuRakuPush2_WaitButtonsOpen(void);
void DWCUtilRakuRakuPush2_Main(void);
void DWCUtilRakuRakuPush2_HandleInput(void);
void DWCUtilRakuRakuPush2_unk_02085b00(void);
void DWCUtilRakuRakuPush2_CheckResult(void);
void DWCUtilRakuRakuPush2_BeginClose(void);
void DWCUtilRakuRakuPush2_StartFadeOut(void);
void DWCUtilRakuRakuPush2_WaitFadeOut(void);
void DWCUtilRakuRakuPush2_CheckProgress(void);
void DWCUtilRakuRakuPush2_WaitMessageResult(void);
void DWCUtilRakuRakuPush2_WaitMessageClosed(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_RAKURAKU_PUSH2_H */
