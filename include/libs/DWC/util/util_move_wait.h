#ifndef LIBS_DWC_UTIL_UTIL_MOVE_WAIT_H
#define LIBS_DWC_UTIL_UTIL_MOVE_WAIT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dd88[];
extern u8 sResult_util_move_wait[];

s32 DWCUtilMoveWait_IsLidClosed(void);
void DWCUtilMoveWait_Init(void);
void DWCUtilMoveWait_LoadGraphics(void);
void DWCUtilMoveWait_StartFadeIn(void);
void DWCUtilMoveWait_WaitFadeIn(void);
void DWCUtilMoveWait_WaitButtonsOpen(void);
void DWCUtilMoveWait_Main(void);
void DWCUtilMoveWait_HandleInput(void);
void DWCUtilMoveWait_unk_020816b8(void);
void DWCUtilMoveWait_CheckResult(void);
void DWCUtilMoveWait_BeginClose(void);
void DWCUtilMoveWait_StartFadeOut(void);
void DWCUtilMoveWait_WaitFadeOut(void);
void DWCUtilMoveWait_OnMultibootEvent(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MOVE_WAIT_H */
