#include <nitro/types.h>

typedef struct {
    s32 x, y, z;
} Vec_01fff480;

typedef struct {
    u32 f0;
    Vec_01fff480 pos;           /* 0x04 */
    fx32 mtx[9];                /* 0x10 */
} Src_01fff480;

typedef struct {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
} Tex_01fff480;

typedef struct {
    const void *vtbl;           /* 0x000 */
    u8 pad4[0xc];
    Src_01fff480 *src;          /* 0x010 */
    Vec_01fff480 pts[32];       /* 0x014 */
    Vec_01fff480 offset;        /* 0x194 */
    s32 f1a0;                   /* 0x1a0 */
    s32 f1a4;                   /* 0x1a4 */
    s32 f1a8;                   /* 0x1a8 */
    u16 f1ac;                   /* 0x1ac */
    u8 pad1ae[2];
    Tex_01fff480 *tex;          /* 0x1b0 */
} UnkStruct_01fff480;

typedef struct {
    u8 pad0[0xac];
    Vec_01fff480 trans;         /* 0xac */
    Vec_01fff480 scale;         /* 0xb8 */
} Glb_01fff480;

typedef struct {
    u8 pad0[0x28];
    Vec_01fff480 pos;
} Cam_01fff480;

typedef struct {
    u8 pad0[0x48];
    Cam_01fff480 *f48;
} Game_01fff480;

extern Glb_01fff480 data_027e009c;
extern fx32 data_027e0124[9];
extern Game_01fff480 *data_027e006c;
extern fx32 data_02107f0c;

void func_020ccd04(const Vec_01fff480 *v, const fx32 *m, Vec_01fff480 *out);
void func_020cc6a8(fx32 *m);
void func_020d5158(const void *src, void *dst);
void func_020393a8(void);
void func_020c6050(void);
void func_020cdb08(const Vec_01fff480 *a, const Vec_01fff480 *b, Vec_01fff480 *out);
void func_020cdbe8(const Vec_01fff480 *a, Vec_01fff480 *b);

static inline fx32 FxMul(fx32 a, fx32 b) { return (fx32)(((s64)a * b + 0x800LL) >> 12); }

static inline void SetV(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void CopyV(Vec_01fff480 *d, const Vec_01fff480 *s)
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
void func_01fff480(UnkStruct_01fff480 *p, s32 n)
{
    fx32 m[9];
    Vec_01fff480 cam;
    Vec_01fff480 c;
    Vec_01fff480 rel;
    Vec_01fff480 toCam;
    Vec_01fff480 dir;
    Vec_01fff480 scale;
    Vec_01fff480 trans;
    Vec_01fff480 p1;
    Vec_01fff480 p2;
    Vec_01fff480 v;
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
        x = p->src->pos.x;
        y = p->src->pos.y;
        z = p->src->pos.z;
        if (p->offset.x != 0 || p->offset.y != 0 || p->offset.z != 0) {
            Vec_01fff480 ofs;
            func_020ccd04(&p->offset, p->src->mtx, &ofs);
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
    func_020cc6a8(m);
    func_020d5158(m, data_027e0124);
    SetV((s32 *)&scale, 0x400000, 0x400000, 0x400000);
    data_027e009c.scale.x = scale.x >> 3;
    data_027e009c.scale.y = scale.y >> 3;
    data_027e009c.scale.z = scale.z >> 3;
    {
        Vec_01fff480 *q = &p->pts[idx];
        bx = q->x;
        by = q->y;
        bz = q->z;
    }
    SetV((s32 *)&trans, bx << 10, by << 10, bz << 10);
    data_027e009c.trans.x = trans.x >> 3;
    data_027e009c.trans.y = trans.y >> 3;
    data_027e009c.trans.z = trans.z >> 3;
    func_020393a8();
    func_020c6050();
    *(vu32 *)0x040004a8 = 0x58920000 | (p->tex->f18 >> 3);
    *(vu32 *)0x040004ac = p->tex->f1c >> 4;
    *(vu32 *)0x040004c0 = 0x8000 | p->f1ac;
    *(vu32 *)0x040004c4 = 0;
    *(vu32 *)0x040004a4 = 0x010f00c0;
    *(vu32 *)0x04000500 = 3;
    {
        Vec_01fff480 *q = &data_027e006c->f48->pos;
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
            func_020cdb08(&toCam, &dir, &c);
            if (c.x != 0 || c.y != 0 || c.z != 0) {
                func_020cdbe8(&c, &c);
                c.x = FxMul(c.x, data_02107f0c) >> 10;
                c.y = FxMul(c.y, data_02107f0c) >> 10;
                c.z = FxMul(c.z, data_02107f0c) >> 10;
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
