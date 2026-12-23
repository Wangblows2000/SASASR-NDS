#ifndef LIBS_DWC_UTIL_UTIL_ERROR_H
#define LIBS_DWC_UTIL_UTIL_ERROR_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 kFontByLanguage_util_error[];
extern const u16 kCodePositions_util_error[];
extern const u16 data_020fda6e[];
extern u8 data_0210df24[];
extern char data_0210df38[];
extern s32 sErrorCode_util_error;

void DWCUtilError_Init(void);
void DWCUtilError_LoadGraphics(void);
void DWCUtilError_DrawError(void);
void DWCUtilError_StartFadeIn(void);
void DWCUtilError_WaitFadeIn(void);
void DWCUtilError_WaitButtonsOpen(void);
void DWCUtilError_Main(void);
void DWCUtilError_HandleInput(void);
void DWCUtilError_unk_02083dac(void);
void DWCUtilError_CheckResult(void);
void DWCUtilError_BeginClose(void);
void DWCUtilError_StartFadeOut(void);
void DWCUtilError_WaitFadeOut(void);
void DWCUtilError_SetCode(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_ERROR_H */
