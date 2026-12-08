#include <nitro/types.h>

#pragma thumb on

extern vu16 *data_020fe358[];

void func_020c5918(u32 *w, u32 *h, int bg) {
    int size;
    int no = bg & 3;
    size = (*data_020fe358[bg] & 0xc000) >> 14;
    int mode = *(vu32 *)(bg <= 3 ? 0x04000000 : 0x04001000) & 7;
    if ((no == 2 && (mode == 2 || mode >= 4)) || (no == 3 && mode >= 1)) {
        *h = *w = 16 << size;
    } else {
        *w = (size & 1) ? 64 : 32;
        *h = (size & 2) ? 64 : 32;
    }
}

#pragma thumb reset
