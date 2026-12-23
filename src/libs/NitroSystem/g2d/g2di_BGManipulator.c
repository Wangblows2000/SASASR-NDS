#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2di_BGManipulator.h"
#include "libs/NitroSystem/g2d/g2d_Screen.h"

#pragma thumb on

void NNSi_G2dBGGetCharSize(u32 *w, u32 *h, int bg) {
    int size;
    int no = bg & 3;
    size = (*(vu16 *)DSREG((u32)kBGnCntAddr_g2di_BGManipulator[bg]) & 0xc000) >> 14;
    int mode = *(vu32 *)(bg <= 3 ? DSREG(0x04000000) : DSREG(0x04001000)) & 7;
    if ((no == 2 && (mode == 2 || mode >= 4)) || (no == 3 && mode >= 1)) {
        *h = *w = 16 << size;
    } else {
        *w = (size & 1) ? 64 : 32;
        *h = (size & 2) ? 64 : 32;
    }
}

#pragma thumb reset
