#ifndef LIBS_NITROSDK_FS_FS_OVERLAY_H
#define LIBS_NITROSDK_FS_FS_OVERLAY_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fs/fs_romfat.h"

typedef struct FSiOverlayState FSiOverlayState;


#ifdef __cplusplus
extern "C" {
#endif

extern u8 fsi_def_digest_key[];
extern u8 data_02113a68[];
extern u8 SDK_OVERLAY_DIGEST[];
extern FSiOverlayState sRomArchive_fs_overlay;
extern u8 fsi_ovt9[];
extern u8 fsi_ovt7[];

void FSi_InitOverlay(void);
BOOL FSi_CompareDigest(const u32 *digest, const void *data, u32 len, BOOL lock);
void FS_AttachOverlayTable(int a, void *b, u32 c);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FS_FS_OVERLAY_H */
