#ifndef LIBS_NITROSDK_FS_FS_API_H
#define LIBS_NITROSDK_FS_FS_API_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 is_init_fs_api[];

void FS_Init(s32 p0);
s32 FS_IsAvailable(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FS_FS_API_H */
