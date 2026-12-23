#ifndef LIBS_DWC_AC_AC_APKEY_H
#define LIBS_DWC_AC_AC_APKEY_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/ac/ac_main.h"

typedef struct ApKeyStrings ApKeyStrings;
typedef struct UnkPerm_02070a4c UnkPerm_02070a4c;

struct UnkPerm_02070a4c {
    u8 idx[0x18];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kUsbKeyPermutation_ac_apkey[];
extern u8 kUsbKeyNibbles_ac_apkey[];
extern UnkPerm_02070a4c kShopSsidPermutation_ac_apkey;
extern ApKeyStrings sKeyStrings_ac_apkey;
extern u8 data_0210c09c[];
extern u8 data_0210c0a8[];

BOOL DWCi_AC_IsShopSsid(const void *src);
void DWCi_AC_MakeShopWepKey(const void *a, void *b);
void DWCi_AC_GetShopSpotInfo(const void *src, void *dst);
s32 DWCi_AC_IsUsbSsid(s32 p0);
void DWCi_AC_MakeUsbWepKey(s32 p0);
void DWCi_AC_DecodeShopSsid(const void *src, u8 *out);
void DWCi_AC_HashToWepKey(const void *data, void *out);
void DWCi_AC_CalcUsbWepKey(u8 *src, u8 *dst);
s32 DWCi_AC_Base64CharToValue(u32 c);
s32 DWCi_AC_Base64Decode(const u8 *src, u8 *dst, u32 len, u32 cap);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AC_AC_APKEY_H */
