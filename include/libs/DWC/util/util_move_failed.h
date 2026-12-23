#ifndef LIBS_DWC_UTIL_UTIL_MOVE_FAILED_H
#define LIBS_DWC_UTIL_UTIL_MOVE_FAILED_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dd60[];
extern u8 sWork_util_move_failed[];

void DWCUtilMoveFailed_Init(void);
void DWCUtilMoveFailed_LoadGraphics(void);
void DWCUtilMoveFailed_StartFadeIn(void);
void DWCUtilMoveFailed_WaitFadeIn(void);
void DWCUtilMoveFailed_WaitButtonsOpen(void);
void DWCUtilMoveFailed_Main(void);
void DWCUtilMoveFailed_HandleInput(void);
void DWCUtilMoveFailed_unk_020811e8(void);
void DWCUtilMoveFailed_CheckResult(void);
void DWCUtilMoveFailed_BeginClose(void);
void DWCUtilMoveFailed_StartFadeOut(void);
void DWCUtilMoveFailed_WaitFadeOut(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MOVE_FAILED_H */
