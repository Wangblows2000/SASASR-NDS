#ifndef ENGINE_RESOURCE_UIFILE_H
#define ENGINE_RESOURCE_UIFILE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 sUseLargeReadBuffer;

void UiFile_SetUseLargeReadBuffer(s32 p0);
u32 UiFile_Load(const char *path, u8 **outBuf, u32 *outSize);
u32 UiFile_GetSize(const char *path);
s32 UiFile_IsLoadFinished(void);
void UiFile_ReleaseHandle(void);
u32 UiFile_LoadCompressed(const char *path, void **outBuf, u32 *outSize);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_RESOURCE_UIFILE_H */
