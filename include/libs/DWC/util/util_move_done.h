#ifndef LIBS_DWC_UTIL_UTIL_MOVE_DONE_H
#define LIBS_DWC_UTIL_UTIL_MOVE_DONE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void DWCUtilMoveDone_Init(void);
void DWCUtilMoveDone_SetBgPriorities(void);
void DWCUtilMoveDone_StartFadeIn(void);
void DWCUtilMoveDone_WaitFadeIn(void);
void DWCUtilMoveDone_WaitButtonsOpen(void);
void DWCUtilMoveDone_Main(void);
void DWCUtilMoveDone_HandleInput(void);
void DWCUtilMoveDone_unk_02080af8(void);
void DWCUtilMoveDone_CheckResult(void);
void DWCUtilMoveDone_BeginClose(void);
void DWCUtilMoveDone_StartFadeOut(void);
void DWCUtilMoveDone_PowerOff(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MOVE_DONE_H */
