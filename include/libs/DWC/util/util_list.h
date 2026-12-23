#ifndef LIBS_DWC_UTIL_UTIL_LIST_H
#define LIBS_DWC_UTIL_UTIL_LIST_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void DWCUtilList_Create(void);
void DWCUtilList_Destroy(void *p);
void DWCUtilList_Remove(u8 *p0);
void DWCUtilList_InsertBefore(u8 *p0, u8 *p1);
void DWCUtilList_Append(s32 p0);
void DWCUtilList_Prepend(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_LIST_H */
