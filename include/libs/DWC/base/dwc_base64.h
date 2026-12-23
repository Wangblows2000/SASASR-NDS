#ifndef LIBS_DWC_BASE_DWC_BASE64_H
#define LIBS_DWC_BASE_DWC_BASE64_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern char *sBase64Digits_dwc_base64;

s32 DWC_Base64Encode(const u8 *src, u32 len, char *dst, u32 cap);
s32 DWC_Base64Decode(const char *src, s32 len, u8 *dst, u32 cap);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_BASE_DWC_BASE64_H */
