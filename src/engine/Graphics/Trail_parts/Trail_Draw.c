#include <nitro/types.h>
#include "engine/Graphics/Trail.h"
#include "engine/Graphics/G3dState.h"
#include "engine/Model/Model.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_vec.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSystem/g3d/gecom.h"

typedef struct Glb_01fff480 Glb_01fff480;

struct Glb_01fff480 {
    u8 pad0[0xac];
    VecFx32 trans;         /* 0xac */
    VecFx32 scale;         /* 0xb8 */
};

static inline fx32 FxMul(fx32 a, fx32 b) { return (fx32)(((s64)a * b + 0x800LL) >> 12); }

static inline void SetV(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void CopyV(VecFx32 *d, const VecFx32 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void TexCoord(fx32 s, fx32 t)
{
    *(vu32 *)0x04000488 = (u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16);
}

static inline void Vtx(s16 x, s16 y, s16 z)
{
    *(vu32 *)0x0400048c = (u16)x | ((u32)(u16)y << 16);
    *(vu32 *)0x0400048c = (u16)z;
}

/* Ribbon trail behind a moving object: record n new points in a 32-entry ring,
   then draw the last f1a0 of them as a camera-facing textured quad strip. */
void Trail_Draw(UnkStruct_01fff480 *p, s32 n)
{
    fx32 m[9];
    VecFx32 cam;
    VecFx32 c;
    VecFx32 rel;
    VecFx32 toCam;
    VecFx32 dir;
    VecFx32 scale;
    VecFx32 trans;
    VecFx32 p1;
    VecFx32 p2;
    VecFx32 v;
    s32 cx, cy, cz;
    s32 bx, by, bz;
    s32 idx;
    s32 i;
    s32 k;
    fx32 t;
    fx32 tv;

    for (k = 0; k < n; k++) {
        s32 x, y, z;
        p->f1a8++;
        if (p->f1a8 >= 4) {
            p->f1a4++;
            if (p->f1a4 == 32) {
                p->f1a4 = 0;
            }
            p->f1a8 = 0;
        }
        x = p->src->position.x;
        y = p->src->position.y;
        z = p->src->position.z;
        if (p->offset.x != 0 || p->offset.y != 0 || p->offset.z != 0) {
            VecFx32 ofs;
            MTX_MultVec33(&p->offset, p->src->rotation.a, &ofs);
            x += ofs.x;
            y += ofs.y;
            z += ofs.z;
        }
        SetV((s32 *)&v, x >> 10, y >> 10, z >> 10);
        CopyV(&p->pts[p->f1a4], &v);
    }
    idx = p->f1a4 - p->f1a0;
    if (idx < 0) {
        idx += 32;
    }
    MTX_Identity33_(m);
    MI_Copy36B(m, data_027e0124);
    SetV((s32 *)&scale, 0x400000, 0x400000, 0x400000);
    (*(Glb_01fff480 *)&gG3dState).scale.x = scale.x >> 3;
    (*(Glb_01fff480 *)&gG3dState).scale.y = scale.y >> 3;
    (*(Glb_01fff480 *)&gG3dState).scale.z = scale.z >> 3;
    {
        VecFx32 *q = &p->pts[idx];
        bx = q->x;
        by = q->y;
        bz = q->z;
    }
    SetV((s32 *)&trans, bx << 10, by << 10, bz << 10);
    (*(Glb_01fff480 *)&gG3dState).trans.x = trans.x >> 3;
    (*(Glb_01fff480 *)&gG3dState).trans.y = trans.y >> 3;
    (*(Glb_01fff480 *)&gG3dState).trans.z = trans.z >> 3;
    G3dState_Flush();
    NNS_G3dGeFlushBuffer();
    *(vu32 *)0x040004a8 = 0x58920000 | (p->tex->f18 >> 3);
    *(vu32 *)0x040004ac = p->tex->f1c >> 4;
    *(vu32 *)0x040004c0 = 0x8000 | p->f1ac;
    *(vu32 *)0x040004c4 = 0;
    *(vu32 *)0x040004a4 = 0x010f00c0;
    *(vu32 *)0x04000500 = 3;
    {
        VecFx32 *q = &gRace->cameras->view.eye;
        cz = q->z >> 10;
        cy = q->y >> 10;
        cx = q->x >> 10;
    }
    SetV((s32 *)&cam, cx, cy, cz);
    tv = 0;
    for (i = 0; i <= p->f1a0; i++, tv += 0x8000) {
        SetV((s32 *)&rel, p->pts[idx].x - bx, p->pts[idx].y - by, p->pts[idx].z - bz);
        t = (i << 12) / p->f1a0;
        if (i < p->f1a0) {
            s32 next;
            SetV((s32 *)&toCam, p->pts[idx].x - cx, p->pts[idx].y - cy, p->pts[idx].z - cz);
            next = idx + 1;
            if (next == 32) {
                next = 0;
            }
            SetV((s32 *)&dir, p->pts[idx].x - p->pts[next].x, p->pts[idx].y - p->pts[next].y, p->pts[idx].z - p->pts[next].z);
            VEC_CrossProduct(&toCam, &dir, &c);
            if (c.x != 0 || c.y != 0 || c.z != 0) {
                VEC_Normalize(&c, &c);
                c.x = FxMul(c.x, kTrailHalfWidth) >> 10;
                c.y = FxMul(c.y, kTrailHalfWidth) >> 10;
                c.z = FxMul(c.z, kTrailHalfWidth) >> 10;
                c.x = FxMul(c.x, t);
                c.y = FxMul(c.y, t);
                c.z = FxMul(c.z, t);
            }
        }
        TexCoord(0, tv);
        SetV((s32 *)&p1, rel.x + c.x, rel.y + c.y, rel.z + c.z);
        Vtx(p1.x, p1.y, p1.z);
        TexCoord(0x10000, tv);
        SetV((s32 *)&p2, rel.x - c.x, rel.y - c.y, rel.z - c.z);
        Vtx(p2.x, p2.y, p2.z);
        idx++;
        if (idx == 32) {
            idx = 0;
        }
    }
    *(vu32 *)0x04000504 = 0;
}
