#ifndef LIBS_DWC_UTIL_UTIL_SAVED_H
#define LIBS_DWC_UTIL_UTIL_SAVED_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dfbc[];
extern u8 data_0210dfd4[];
extern u8 data_0210dfec[];

void DWCUtilSaved_Init(void);
void DWCUtilSaved_LoadGraphics(void);
void DWCUtilSaved_StartFadeIn(void);
void DWCUtilSaved_WaitFadeIn(void);
void DWCUtilSaved_Main(void);
void DWCUtilSaved_unk_02085674(void);
void DWCUtilSaved_unk_02085678(void);
void DWCUtilSaved_StartFadeOut(void);
void DWCUtilSaved_WaitFadeOut(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_SAVED_H */
