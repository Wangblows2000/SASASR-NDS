#ifndef LIBS_DWC_UTIL_UTIL_ERASE_H
#define LIBS_DWC_UTIL_UTIL_ERASE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dc70[];
extern u8 sIsConfirmed_util_erase;

void DWCUtilErase_Init(void);
void DWCUtilErase_LoadGraphics(void);
void DWCUtilErase_StartFadeIn(void);
void DWCUtilErase_WaitFadeIn(void);
void DWCUtilErase_WaitButtonsOpen(void);
void DWCUtilErase_Main(void);
void DWCUtilErase_HandleInput(void);
void DWCUtilErase_unk_0207fd98(void);
void DWCUtilErase_CheckResult(void);
void DWCUtilErase_BeginClose(void);
void DWCUtilErase_StartFadeOut(void);
void DWCUtilErase_WaitFadeOut(void);
void DWCUtilErase_WaitMessageResult(void);
void DWCUtilErase_WaitMessageClosed(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_ERASE_H */
