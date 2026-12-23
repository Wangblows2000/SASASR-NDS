/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sFireworkTypeHashGuard[];
extern u8 sFireworkTypeHash[];
extern u8 data_02103f70[];
s32 NameHash_FromString();

void Firework_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sFireworkTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sFireworkTypeHash, data_02103f70);
        *(u32 *)sFireworkTypeHash = t0;
        *(u32 *)sFireworkTypeHashGuard = (*(u32 *)sFireworkTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sFireworkTypeHash;
}

#pragma thumb reset
