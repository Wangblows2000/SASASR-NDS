#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_mtx43.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

// asm: MTX-style identity: stmia block stores C never emits

asm void MTX_Identity43_(void *m) {
    mov r2, #0x1000
    mov r3, #0
    stmia r0!, {r2, r3}
    mov r1, #0
    stmia r0!, {r1, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r3}
    bx lr
}

// asm: MTX-style 43->44 copy: ldmia/stmia register lists C never emits

asm void MTX_Copy43To44_(const void *src, void *dst) {
    stmfd sp!, {r4}
    mov ip, #0
    ldmia r0!, {r2, r3, r4}
    stmia r1!, {r2, r3, r4, ip}
    ldmia r0!, {r2, r3, r4}
    stmia r1!, {r2, r3, r4, ip}
    ldmia r0!, {r2, r3, r4}
    stmia r1!, {r2, r3, r4, ip}
    mov ip, #0x1000
    ldmia r0!, {r2, r3, r4}
    stmia r1!, {r2, r3, r4, ip}
    ldmfd sp!, {r4}
    bx lr
}

void MTX_Concat43(const Mtx43 *a, const Mtx43 *b, Mtx43 *ab) {
    Mtx43 tmp;
    Mtx43 *d;
    fx32 x, y, z;
    fx32 p, q, r;
    if (ab == b) d = &tmp; else d = ab;
    x = a->m[0]; y = a->m[1]; z = a->m[2];
    d->m[0] = (fx32)(((s64)x * b->m[0] + (s64)y * b->m[3] + (s64)z * b->m[6]) >> 12);
    d->m[1] = (fx32)(((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12);
    p = b->m[2]; q = b->m[5]; r = b->m[8];
    d->m[2] = (fx32)(((s64)x * p + (s64)y * q + (s64)z * r) >> 12);
    x = a->m[3]; y = a->m[4]; z = a->m[5];
    d->m[5] = (fx32)(((s64)x * p + (s64)y * q + (s64)z * r) >> 12);
    d->m[4] = (fx32)(((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12);
    p = b->m[0]; q = b->m[3]; r = b->m[6];
    d->m[3] = (fx32)(((s64)x * p + (s64)y * q + (s64)z * r) >> 12);
    x = a->m[6]; y = a->m[7]; z = a->m[8];
    d->m[6] = (fx32)(((s64)x * p + (s64)y * q + (s64)z * r) >> 12);
    d->m[7] = (fx32)(((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12);
    p = b->m[2]; q = b->m[5]; r = b->m[8];
    d->m[8] = (fx32)(((s64)x * p + (s64)y * q + (s64)z * r) >> 12);
    x = a->m[9]; y = a->m[10]; z = a->m[11];
    d->m[11] = (fx32)((((s64)x * p + (s64)y * q + (s64)z * r) >> 12) + b->m[11]);
    d->m[10] = (fx32)((((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12) + b->m[10]);
    d->m[9] = (fx32)((((s64)x * b->m[0] + (s64)y * b->m[3] + (s64)z * b->m[6]) >> 12) + b->m[9]);
    if (d == &tmp) *ab = tmp;
}

void MTX_MultVec43(const VecFx32 *v, const fx32 *m, VecFx32 *out) {
    fx32 x = v->x;
    fx32 y = v->y;
    fx32 z = v->z;
    fx32 tx, ty, tz;
    tx = (fx32)(((s64)x * m[0] + (s64)y * m[3] + (s64)z * m[6]) >> 12);
    tx += m[9];
    ty = (fx32)(((s64)x * m[1] + (s64)y * m[4] + (s64)z * m[7]) >> 12);
    ty += m[10];
    tz = (fx32)(((s64)x * m[2] + (s64)y * m[5] + (s64)z * m[8]) >> 12);
    tz += m[11];
    out->x = tx;
    out->y = ty;
    out->z = tz;
}

void MTX_LookAt(const VecFx32 *cam, const VecFx32 *up, const VecFx32 *at, fx32 *m) {
    VecFx32 vz;
    VecFx32 vx;
    VecFx32 vy;

    vz.x = cam->x - at->x;
    vz.y = cam->y - at->y;
    vz.z = cam->z - at->z;
    VEC_Normalize(&vz, &vz);
    VEC_CrossProduct(up, &vz, &vx);
    VEC_Normalize(&vx, &vx);
    VEC_CrossProduct(&vz, &vx, &vy);
    m[0] = vx.x;
    m[1] = vy.x;
    m[2] = vz.x;
    m[3] = vx.y;
    m[4] = vy.y;
    m[5] = vz.y;
    m[6] = vx.z;
    m[7] = vy.z;
    m[8] = vz.z;
    m[9] = -VEC_DotProduct(cam, &vx);
    m[10] = -VEC_DotProduct(cam, &vy);
    m[11] = -VEC_DotProduct(cam, &vz);
}

