#ifndef LIBS_DWC_UTIL_UTIL_MESSAGE_H
#define LIBS_DWC_UTIL_UTIL_MESSAGE_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilMessages DWCUtilMessages;

struct DWCUtilMessages {
    /* 000 */ const u32 *entries;  /* INF1 + 0x10 */
    /* 004 */ const u8 *texts;  /* DAT1 + 8 */
    /* 008 */ void *file;  /* loaded file, freed by DWCUtilMessage_Unload */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sPool_util_message[];

void DWCUtilMessage_Init(void);
void DWCUtilMessage_Shutdown(void);
DWCUtilMessages *DWCUtilMessage_Load(void *src);
void DWCUtilMessage_Unload(u8 *p0);
s32 DWCUtil_GetMessage(u8 *p0, s32 p1);
s32 DWCUtil_GetMessageWithDigit(u8 *p0, s32 p1, s32 p2, s32 p3);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MESSAGE_H */
