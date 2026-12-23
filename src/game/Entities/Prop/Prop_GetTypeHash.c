/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPropTypeHashGuard[];
extern u8 sPropTypeHash[];
extern u8 data_02104f40[];
s32 NameHash_FromString();

void Prop_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sPropTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sPropTypeHash, data_02104f40);
        *(u32 *)sPropTypeHash = t0;
        *(u32 *)sPropTypeHashGuard = (*(u32 *)sPropTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sPropTypeHash;
}

#pragma thumb reset
