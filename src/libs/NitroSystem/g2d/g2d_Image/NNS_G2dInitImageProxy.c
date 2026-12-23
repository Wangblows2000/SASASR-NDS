#include <nitro/types.h>
#pragma thumb on
void NNS_G2dInitImageProxy(s32 *p) {
    s32 i;
    for (i = 0; i < 3; i++) p[i] = -1;
}
#pragma thumb reset
