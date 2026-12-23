#ifndef LIBS_DWC_UTIL_UTIL_INFO_H
#define LIBS_DWC_UTIL_UTIL_INFO_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dc98[];
extern const char data_0210dcac[];
extern const char data_0210dccc[];
extern const char data_0210dce0[];

void DWCUtilInfo_Init(void);
void DWCUtilInfo_LoadGraphics(void);
void DWCUtilInfo_DrawSystemInfo(void);
void DWCUtilInfo_StartFadeIn(void);
void DWCUtilInfo_WaitFadeIn(void);
void DWCUtilInfo_WaitButtonsOpen(void);
void DWCUtilInfo_Main(void);
void DWCUtilInfo_HandleInput(void);
void DWCUtilInfo_unk_020802fc(void);
void DWCUtilInfo_CheckResult(void);
void DWCUtilInfo_BeginClose(void);
void DWCUtilInfo_StartFadeOut(void);
void DWCUtilInfo_WaitFadeOut(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_INFO_H */
