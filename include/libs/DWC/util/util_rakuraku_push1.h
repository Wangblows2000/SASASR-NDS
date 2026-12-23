#ifndef LIBS_DWC_UTIL_UTIL_RAKURAKU_PUSH1_H
#define LIBS_DWC_UTIL_UTIL_RAKURAKU_PUSH1_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210e000[];
extern u8 sGoNext_util_rakuraku_push1;

s32 DWCUtilRakuRakuPush1_IsLidClosed(void);
void DWCUtilRakuRakuPush1_Init(void);
void DWCUtilRakuRakuPush1_LoadGraphics(void);
void DWCUtilRakuRakuPush1_StartFadeIn(void);
void DWCUtilRakuRakuPush1_WaitFadeIn(void);
void DWCUtilRakuRakuPush1_WaitButtonsOpen(void);
void DWCUtilRakuRakuPush1_Main(void);
void DWCUtilRakuRakuPush1_HandleInput(void);
void DWCUtilRakuRakuPush1_unk_02085824(void);
void DWCUtilRakuRakuPush1_CheckResult(void);
void DWCUtilRakuRakuPush1_BeginClose(void);
void DWCUtilRakuRakuPush1_StartFadeOut(void);
void DWCUtilRakuRakuPush1_WaitFadeOut(void);
void DWCUtilRakuRakuPush1_CheckProgress(void);
void DWCUtilRakuRakuPush1_WaitMessageResult(void);
void DWCUtilRakuRakuPush1_WaitMessageClosed(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_RAKURAKU_PUSH1_H */
