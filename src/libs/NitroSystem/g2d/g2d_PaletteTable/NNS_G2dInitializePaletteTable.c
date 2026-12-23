#include <nitro/types.h>
#pragma thumb on
void NNS_G2dInitializePaletteTable(u16 *p) {
    u16 i;
    for (i = 0; i < 16; i++) p[i] = i;
}
#pragma thumb reset
