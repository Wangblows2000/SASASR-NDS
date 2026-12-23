/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sReplayCameraTypeHashGuard[];
extern u8 sReplayCameraTypeHash[];
extern u8 data_02106d84[];
s32 NameHash_FromString();

void ReplayCamera_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sReplayCameraTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sReplayCameraTypeHash, data_02106d84);
        *(u32 *)sReplayCameraTypeHash = t0;
        *(u32 *)sReplayCameraTypeHashGuard = (*(u32 *)sReplayCameraTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sReplayCameraTypeHash;
}

#pragma thumb reset
