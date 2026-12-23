#include <nitro/types.h>

#pragma thumb on

void Texture_GetDataSizes(u32 fmt, s32 w, s32 h, s32 *size, s32 *palSize) {
    s32 bpp;
    switch (fmt) {
    case 1:
        *palSize = 0x40;
        bpp = 8;
        break;
    case 2:
        *palSize = 8;
        bpp = 2;
        break;
    case 3:
        *palSize = 0x20;
        bpp = 4;
        break;
    case 4:
        *palSize = 0x200;
        bpp = 8;
        break;
    case 6:
        *palSize = 0x10;
        bpp = 8;
        break;
    case 7:
        *palSize = 0;
        bpp = 16;
        break;
    case 0:
    case 5:
    default:
        bpp = 8;
        break;
    }
    *size = (8 << w) * (8 << h) * bpp / 8;
}

#pragma thumb reset
