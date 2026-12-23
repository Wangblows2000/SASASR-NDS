/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_XmlReader_OnAttributeName();

s32 iSAL2_XmlReader_OnAttributeName(void) {
    s32 t0 = iSAL1_XmlReader_OnAttributeName();
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
