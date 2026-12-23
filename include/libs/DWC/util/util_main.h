#ifndef LIBS_DWC_UTIL_UTIL_MAIN_H
#define LIBS_DWC_UTIL_UTIL_MAIN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_keyboard.h"

typedef struct DWCUtil DWCUtil;


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210da08[];
extern DWCUtil gDWCUtil;

s32 DWC_StartUtility(void *p, s32 a, u32 b);
BOOL DWCUtil_SetParams(s32 a, u32 b);
void DWCUtil_InitSystem(void);
void DWCUtil_InitGraphics(void);
void DWCUtil_Shutdown(void);
void DWCUtil_SetState(s32 p0);
void DWCUtil_SetTransition(s32 p0, s32 p1);
void DWCUtil_GetTransition(u8 *p0, u8 *p1);
void DWCUtil_SetSceneArgs(s32 p0, s32 p1);
void DWCUtil_GetSceneArgs(u8 *p0, u8 *p1);
s32 DWCUtil_GetLanguage(void);
u32 DWCUtil_GetStartMenu(void);
s32 DWCUtil_HasOption(s32 p0);
void DWCUtil_RequestExit(void);
s32 DWCUtil_GetLanguageCode(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MAIN_H */
