#ifndef LIBS_DWC_UTIL_UTIL_MOVE_WARNING_H
#define LIBS_DWC_UTIL_UTIL_MOVE_WARNING_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dd38[];
extern u8 sIsAccepted_util_move_warning;

void DWCUtilMoveWarning_Init(void);
void DWCUtilMoveWarning_LoadGraphics(void);
void DWCUtilMoveWarning_StartFadeIn(void);
void DWCUtilMoveWarning_WaitFadeIn(void);
void DWCUtilMoveWarning_WaitButtonsOpen(void);
void DWCUtilMoveWarning_Main(void);
void DWCUtilMoveWarning_HandleInput(void);
void DWCUtilMoveWarning_unk_02080e38(void);
void DWCUtilMoveWarning_CheckResult(void);
void DWCUtilMoveWarning_BeginClose(void);
void DWCUtilMoveWarning_StartFadeOut(void);
void DWCUtilMoveWarning_WaitFadeOut(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MOVE_WARNING_H */
