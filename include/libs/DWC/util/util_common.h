#ifndef LIBS_DWC_UTIL_UTIL_COMMON_H
#define LIBS_DWC_UTIL_UTIL_COMMON_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_020fd4d4 UnkStruct_020fd4d4;

struct UnkStruct_020fd4d4 { u16 x0; u16 x2; };

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kLanguageLetters_util_common[];
extern u8 kTextFlags_util_common[];
extern const UnkStruct_020fd4d4 kNamePositions_util_common[];
extern const UnkStruct_020fd4d4 data_020fd4d6[];
extern u8 data_0210d5dc[];
extern u8 sIsTopMessageShown_util_common[];
extern u8 sPath_util_common[];

void DWCUtil_InitTopMessage(void);
BOOL DWCUtil_DrawTopMessage(void *a, void *b, void *c);
s32 DWCUtil_ClearTopMessage(void);
s32 DWCUtil_LocalizePath(u8 *p0);
void DWCUtil_LoadGraphic(void *name, void (*load)(void *, int, u32));
void DWCUtil_ShowStepBar(void *p);
void DWCUtil_ShowButtonBar(void *p);
void DWCUtil_DrawMessage(s32 p0);
void DWCUtil_DrawMessageWithName(const void *a, void *b);
s32 DWCUtil_GetMessageTextFlags(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_COMMON_H */
