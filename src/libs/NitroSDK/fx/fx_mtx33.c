#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_cp.h"

void MTX_Identity33_(void *m) {
    fx32 *p = m;
    s32 i;
    for (i = 0; i < 9; i++) {
        p[i] = (i & 3) == 0 ? 0x1000 : 0;
    }
}

void MTX_Transpose33_(const fx32 *src, fx32 *dst) {
    /* everything is read first: src may be dst */
    fx32 m01 = src[1], m02 = src[2], m12 = src[5];
    dst[0] = src[0];
    dst[1] = src[3];
    dst[2] = src[6];
    dst[5] = src[7];
    dst[4] = src[4];
    dst[8] = src[8];
    dst[3] = m01;
    dst[6] = m02;
    dst[7] = m12;
}

