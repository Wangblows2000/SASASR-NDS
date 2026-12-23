// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

void AOSS_MakeScrambleMask(s32 round, char *out, s32 len, const char *key, s32 keylen) {
    s32 half = len / 2;
    s32 k = round % keylen;
    s32 j;
    for (j = 0; j < half; j++) {
        out[j] = j;
        out[j] ^= key[k++];
        if (k >= keylen) {
            k = 0;
        }
    }
}

#pragma thumb reset
