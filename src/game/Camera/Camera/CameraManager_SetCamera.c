// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_020103c4 {
    fx32 x;
    fx32 y;
    fx32 z;
};

struct Cam_020103c4 {
    virtual void v0();
    virtual void v1();
    virtual void Activate();
};

struct View_020103c4 {
    Vec_020103c4 pos;
    Vec_020103c4 at;
    s32 f18[4];
};

struct Obj_020103c4 {
    Cam_020103c4 *cams[7];
    Cam_020103c4 *cur;
    s32 curId;
    u8 pad24[4];
    View_020103c4 view;     /* 0x28 */
    View_020103c4 start;    /* 0x50 */
    s32 f78;
    s32 f7c;
    u8 pad80[4];
    s32 f84;
    s32 f88;
};

extern "C" {
void VEC_Normalize(const Vec_020103c4 *src, Vec_020103c4 *dst);
void CameraManager_SetCamera(Obj_020103c4 *o, s32 id, s32 v);
}

static inline fx32 Mul_020103c4(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

static inline void VecSubEq_020103c4(Vec_020103c4 *a, const Vec_020103c4 *b)
{
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline void VecScale_020103c4(const Vec_020103c4 *a, fx32 s, Vec_020103c4 *out)
{
    out->x = Mul_020103c4(a->x, s);
    out->y = Mul_020103c4(a->y, s);
    out->z = Mul_020103c4(a->z, s);
}

static inline void VecAdd_020103c4(const Vec_020103c4 *a, const Vec_020103c4 *b, Vec_020103c4 *out)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

#pragma thumb on

void CameraManager_SetCamera(Obj_020103c4 *o, s32 id, s32 v)
{
    Cam_020103c4 *c;
    Vec_020103c4 *d;

    if (o->curId == id) {
        return;
    }
    c = o->cams[id];
    if (c == 0) {
        return;
    }
    o->cur = c;
    c->Activate();
    o->curId = id;
    o->f78 = v;
    o->f7c = v;
    /* copy, then subtract in place: the dead stores vanish but fix the load order */
    d = &o->start.at;
    o->start.pos = o->view.pos;
    o->start.at = o->view.at;
    VecSubEq_020103c4(&o->start.at, &o->view.pos);
    VEC_Normalize(d, d);
    VecScale_020103c4(&o->start.at, 0x64000, &o->start.at);
    VecAdd_020103c4(&o->start.at, &o->view.pos, &o->start.at);
    o->start.f18[0] = o->view.f18[0];
    o->start.f18[1] = o->view.f18[1];
    o->start.f18[2] = o->view.f18[2];
    o->start.f18[3] = o->view.f18[3];
    if (o->f78) {
        o->f84 = 0x1000;
        o->f88 = 0;
    } else {
        o->f84 = 0;
        o->f88 = 0;
    }
}

#pragma thumb reset
