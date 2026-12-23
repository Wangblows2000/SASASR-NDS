/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sASFXPropTypeHashGuard[];
extern u8 sASFXPropTypeHash[];
extern u8 data_02107d30[];
s32 NameHash_FromString();

void ASFXProp_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sASFXPropTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sASFXPropTypeHash, data_02107d30);
        *(u32 *)sASFXPropTypeHash = t0;
        *(u32 *)sASFXPropTypeHashGuard = (*(u32 *)sASFXPropTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sASFXPropTypeHash;
}

#pragma thumb reset
