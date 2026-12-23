/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTrapTypeHashGuard[];
extern u8 sTrapTypeHash[];
extern u8 data_02104aa8[];
s32 NameHash_FromString();

void Trap_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sTrapTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sTrapTypeHash, data_02104aa8);
        *(u32 *)sTrapTypeHash = t0;
        *(u32 *)sTrapTypeHashGuard = (*(u32 *)sTrapTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sTrapTypeHash;
}

#pragma thumb reset
