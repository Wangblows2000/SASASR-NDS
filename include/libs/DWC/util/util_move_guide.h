#ifndef LIBS_DWC_UTIL_UTIL_MOVE_GUIDE_H
#define LIBS_DWC_UTIL_UTIL_MOVE_GUIDE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void DWCUtilMoveGuide_Init(void);
void DWCUtilMoveGuide_SetBgPriorities(void);
void DWCUtilMoveGuide_StartFadeIn(void);
void DWCUtilMoveGuide_WaitFadeIn(void);
void DWCUtilMoveGuide_WaitButtonsOpen(void);
void DWCUtilMoveGuide_Main(void);
void DWCUtilMoveGuide_HandleInput(void);
void DWCUtilMoveGuide_unk_02080c6c(void);
void DWCUtilMoveGuide_CheckResult(void);
void DWCUtilMoveGuide_BeginClose(void);
void DWCUtilMoveGuide_StartFadeOut(void);
void DWCUtilMoveGuide_WaitFadeOut(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MOVE_GUIDE_H */
