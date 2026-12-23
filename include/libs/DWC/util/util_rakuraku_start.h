#ifndef LIBS_DWC_UTIL_UTIL_RAKURAKU_START_H
#define LIBS_DWC_UTIL_UTIL_RAKURAKU_START_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210e03c[];
extern u8 data_0210e054[];
extern u8 data_0210e06c[];
extern u8 sGoNext_util_rakuraku_start;

s32 DWCUtilRakuRakuStart_IsLidClosed(void);
void DWCUtilRakuRakuStart_Init(void);
void DWCUtilRakuRakuStart_LoadGraphics(void);
void DWCUtilRakuRakuStart_StartFadeIn(void);
void DWCUtilRakuRakuStart_WaitFadeIn(void);
void DWCUtilRakuRakuStart_WaitButtonsOpen(void);
void DWCUtilRakuRakuStart_Main(void);
void DWCUtilRakuRakuStart_HandleInput(void);
void DWCUtilRakuRakuStart_unk_02085fc0(void);
void DWCUtilRakuRakuStart_CheckResult(void);
void DWCUtilRakuRakuStart_BeginClose(void);
void DWCUtilRakuRakuStart_StartFadeOut(void);
void DWCUtilRakuRakuStart_WaitFadeOut(void);
void DWCUtilRakuRakuStart_CheckProgress(void);
void DWCUtilRakuRakuStart_WaitMessageResult(void);
void DWCUtilRakuRakuStart_WaitMessageClosed(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_RAKURAKU_START_H */
