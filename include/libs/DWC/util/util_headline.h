#ifndef LIBS_DWC_UTIL_UTIL_HEADLINE_H
#define LIBS_DWC_UTIL_UTIL_HEADLINE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 kFiles_util_headline[];
extern u8 data_0210d810[];
extern u8 sBuffer_util_headline[];

void DWCUtilHeadline_Init(void);
void DWCUtilHeadline_Shutdown(void);
void DWCUtilHeadline_Show(s32 p0);
void DWCUtilHeadline_ShowConnectionSettings(void);
void DWCUtilHeadline_ShowSettingList(void);
void DWCUtilHeadline_UploadTask(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_HEADLINE_H */
