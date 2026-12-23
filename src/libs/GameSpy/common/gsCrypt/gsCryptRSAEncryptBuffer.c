/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsiCryptRSAEncryptPkcs1();

void gsCryptRSAEncryptBuffer(s32 p0, s32 p1, s32 p2, s32 p3) {
    gsiCryptRSAEncryptPkcs1(p0, p1, p2, p3);
}

#pragma thumb reset
