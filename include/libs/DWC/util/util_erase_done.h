#ifndef LIBS_DWC_UTIL_UTIL_ERASE_DONE_H
#define LIBS_DWC_UTIL_UTIL_ERASE_DONE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dc84[];

void DWCUtilEraseDone_Init(void);
void DWCUtilEraseDone_LoadGraphics(void);
void DWCUtilEraseDone_StartFadeIn(void);
void DWCUtilEraseDone_WaitFadeIn(void);
void DWCUtilEraseDone_WaitButtonsOpen(void);
void DWCUtilEraseDone_Main(void);
void DWCUtilEraseDone_HandleInput(void);
void DWCUtilEraseDone_unk_02080004(void);
void DWCUtilEraseDone_CheckResult(void);
void DWCUtilEraseDone_BeginClose(void);
void DWCUtilEraseDone_StartFadeOut(void);
void DWCUtilEraseDone_PowerOff(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_ERASE_DONE_H */
