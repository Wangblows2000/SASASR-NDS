/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Http_CertCallback(s32 p0) {
    s32 v0 = (s32)p0;
    if ((0x8000 & (s32)p0) != 0) {
        v0 = (v0 & -32769);
    }
    return v0;
}

#pragma thumb reset
