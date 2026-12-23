#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2di_Mtx32.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on
void NNSi_G2dMtxConcat32(const UnkMtx_020c2cf0 *a, const UnkMtx_020c2cf0 *b, UnkMtx_020c2cf0 *ab)
{
    UnkMtx_020c2cf0 tmp;
    UnkMtx_020c2cf0 *p;

    if (ab == b) {
        p = &tmp;
    } else {
        p = ab;
    }

    p->m[0] = (fx32)(((u64)(s64)a->m[0] * b->m[0] + (u64)(s64)a->m[1] * b->m[2]) >> 12);
    p->m[1] = (fx32)(((u64)(s64)a->m[0] * b->m[1] + (u64)(s64)a->m[1] * b->m[3]) >> 12);
    p->m[2] = (fx32)(((u64)(s64)a->m[2] * b->m[0] + (u64)(s64)a->m[3] * b->m[2]) >> 12);
    p->m[3] = (fx32)(((u64)(s64)a->m[2] * b->m[1] + (u64)(s64)a->m[3] * b->m[3]) >> 12);
    p->m[4] = b->m[4] + (fx32)(((u64)(s64)a->m[4] * b->m[0] + (u64)(s64)a->m[5] * b->m[2]) >> 12);
    p->m[5] = b->m[5] + (fx32)(((u64)(s64)a->m[4] * b->m[1] + (u64)(s64)a->m[5] * b->m[3]) >> 12);

    if (p == &tmp) {
        *ab = tmp;
    }
}
#pragma thumb reset
