/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTriggerLocatorTypeHashGuard[];
extern u8 sTriggerLocatorTypeHash[];
extern u8 data_021077f0[];
s32 NameHash_FromString();

void TriggerLocator_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sTriggerLocatorTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sTriggerLocatorTypeHash, data_021077f0);
        *(u32 *)sTriggerLocatorTypeHash = t0;
        *(u32 *)sTriggerLocatorTypeHashGuard = (*(u32 *)sTriggerLocatorTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sTriggerLocatorTypeHash;
}

#pragma thumb reset
