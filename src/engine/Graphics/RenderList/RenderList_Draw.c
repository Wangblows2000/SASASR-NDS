// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_01fff010 {
    fx32 x, y, z;
};

struct Mtx33_01fff010 {
    Vec_01fff010 r[3];
};

struct Mtx43_01fff010 {
    fx32 m[12];
};

struct Mtx44_01fff010 {
    fx32 m[16];
};

struct Plane_01fff010 {
    fx32 v[4];
};

/* Drawable registered in a layer list. */
struct Ent_01fff010 {
    virtual void v0();
    virtual void v1();
    virtual void Draw(s32 ticks, fx32 depth);
    virtual void v3();
    virtual void v4();
    virtual BOOL GetBounds(Vec_01fff010 *pos, fx32 *radius, fx32 *range);
    u8 f4;                  /* 0x04: visible */
    u8 pad5[3];
    s32 f8;                 /* 0x08: group, -1 for none */
    s16 fc;                 /* 0x0c: index in the list */
    u8 fe;                  /* 0x0e: light mode */
};

struct View_01fff010 {
    Vec_01fff010 eye;
    Vec_01fff010 at;
    Vec_01fff010 up;
};

struct Scene_01fff010 {
    u8 f0;
    u8 pad1[3];
    Ent_01fff010 *items[4][512];    /* 0x0004 */
    s32 counts[4];                  /* 0x2004 */
    u8 enabled[4];                  /* 0x2014 */
    u8 groups[0x20];                /* 0x2018 */
    View_01fff010 view;             /* 0x2038 */
    s32 mode;                       /* 0x205c */
    View_01fff010 game;             /* 0x2060 */
    s32 yaw;                        /* 0x2084 */
    s32 pitch;                      /* 0x2088 */
    fx32 fovy;                      /* 0x208c */
    Vec_01fff010 pos;               /* 0x2090 */
    u8 f209c;                       /* 0x209c: paused */
    u8 pad209d[3];
    Plane_01fff010 planes[5];       /* 0x20a0 */
};

struct Pad_01fff010 {
    s32 key[15];
};

struct Proj_01fff010 {
    u8 pad0[8];
    fx32 fovy;
};

struct D11c_01fff010 {
    u8 pad0[0x44];
    Vec_01fff010 f44;
    Vec_01fff010 f50;
    Vec_01fff010 f5c;
    u32 f68;
};

extern "C" {
extern Pad_01fff010 *gPad;
extern void *gDebugMenu;
extern Proj_01fff010 *gDisplay;
extern D11c_01fff010 data_027e011c;
extern Mtx43_01fff010 data_027e00f0;
extern Mtx44_01fff010 data_027e00a4;
extern Scene_01fff010 *gRenderList;
extern Mtx33_01fff010 gCameraBasis;
extern Mtx33_01fff010 gCameraBasisUpright;
extern void *gSceneLight;
extern void (*kLayerBeginFuncs[4])(void);
extern void (*kLayerEndFuncs[4])(void);

s32 DebugMenu_IsPadEnabled(void *, s32);
void RenderList_UpdateView(Scene_01fff010 *self);
void MTX_LookAt(const Vec_01fff010 *cam, const Vec_01fff010 *up, const Vec_01fff010 *at, Mtx43_01fff010 *m);
void VEC_Normalize(const Vec_01fff010 *a, Vec_01fff010 *b);
void VEC_CrossProduct(const Vec_01fff010 *a, const Vec_01fff010 *b, Vec_01fff010 *out);
void Display_UpdateProjection(Proj_01fff010 *p);
void SceneLight_Apply(void *light);
void MTX_Copy43To44_(const Mtx43_01fff010 *src, Mtx44_01fff010 *dst);
void MTX_Concat44(const Mtx44_01fff010 *a, const Mtx44_01fff010 *b, Mtx44_01fff010 *ab);
void Frustum_FromClipMatrix(Plane_01fff010 *out, const Mtx44_01fff010 *m, u8 normalize);
fx32 Plane_GetDistance(const Plane_01fff010 *p, const Vec_01fff010 *v);
void RenderList_Draw(Scene_01fff010 *self, s32 n);
}

static inline fx32 FxMul_01fff010(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Set_01fff010(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Shr3_01fff010(Vec_01fff010 *d, const s32 *v)
{
    s32 y = v[1];
    s32 z = v[2];
    s32 x = v[0];
    d->x = x >> 3;
    d->y = y >> 3;
    d->z = z >> 3;
}

static inline void Sub_01fff010(s32 *out, const s32 *a, const s32 *b)
{
    fx32 z = a[2] - b[2];
    fx32 y = a[1] - b[1];
    fx32 x = a[0] - b[0];
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Copy_01fff010(s32 *d, const s32 *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static inline BOOL Held_01fff010(int pad, int k)
{
    Pad_01fff010 *p = gPad;
    if (DebugMenu_IsPadEnabled(gDebugMenu, 2) || pad == 0) {
        if (p->key[k] == 1) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

static inline void LookAt_01fff010(const Vec_01fff010 *eye, const Vec_01fff010 *up, const Vec_01fff010 *at)
{
    Shr3_01fff010(&data_027e011c.f44, (s32 *)eye);
    Copy_01fff010((s32 *)&data_027e011c.f50, (s32 *)up);
    Shr3_01fff010(&data_027e011c.f5c, (s32 *)at);
    MTX_LookAt(&data_027e011c.f44, up, &data_027e011c.f5c, &data_027e00f0);
}

static inline void Norm_01fff010(s32 *out, Vec_01fff010 *t, const s32 *v)
{
    Copy_01fff010((s32 *)t, v);
    VEC_Normalize(t, t);
    Copy_01fff010(out, (s32 *)t);
}

static inline void Ortho_01fff010(Mtx33_01fff010 *m, Vec_01fff010 *a, Vec_01fff010 *b, Vec_01fff010 *t1, Vec_01fff010 *t2)
{
    Norm_01fff010((s32 *)a, t1, (s32 *)((u32)&m->r[1]));
    Norm_01fff010((s32 *)b, t2, (s32 *)((u32)&m->r[2]));
    VEC_CrossProduct(a, b, &m->r[0]);
    VEC_Normalize(&m->r[0], &m->r[0]);
    VEC_CrossProduct(&m->r[0], a, &m->r[2]);
    VEC_Normalize(&m->r[2], &m->r[2]);
    m->r[1].x = a->x;
    m->r[1].y = a->y;
    m->r[1].z = a->z;
}

static inline BOOL Visible_01fff010(const Plane_01fff010 *planes, const Vec_01fff010 *pos, fx32 radius, fx32 range, fx32 *depth)
{
    Vec_01fff010 t;
    s32 i;
    fx32 d;
    Set_01fff010((s32 *)&t, pos->x >> 3, pos->y >> 3, pos->z >> 3);
    radius >>= 3;
    for (i = 4; i >= 0; i--) {
        d = Plane_GetDistance(&planes[i], &t);
        if (d < -radius) {
            return FALSE;
        }
    }
    if (d > FxMul_01fff010(range, 0xfa0000)) {
        return FALSE;
    }
    *depth = d << 3;
    return TRUE;
}

#pragma thumb on

void RenderList_Draw(Scene_01fff010 *self, s32 n)
{
    Mtx44_01fff010 view44;
    Mtx44_01fff010 clip;
    Vec_01fff010 pos;
    Vec_01fff010 a2, b2, t12, t22;
    Vec_01fff010 a1, b1, t11, t21;
    Vec_01fff010 dn;
    Vec_01fff010 un;
    Vec_01fff010 yaxis;
    Vec_01fff010 diff;
    Vec_01fff010 dir;
    Vec_01fff010 up;
    fx32 radius;
    fx32 range;
    s32 count;
    s32 i;
    fx32 depth;
    int layer;    /* int, not s32: decides its spill slot */
    Ent_01fff010 *e;

    if (Held_01fff010(2, 4)) {
        if (self->mode == 1) {
            self->mode = 0;
        } else {
            self->pos.x = self->game.eye.x;
            self->pos.y = self->game.eye.y;
            self->pos.z = self->game.eye.z;
            self->fovy = gDisplay->fovy;
            self->mode = 1;
        }
    }
    if (!DebugMenu_IsPadEnabled(gDebugMenu, 2)) {
        self->mode = 0;
    }
    if (self->f209c) {
        n = 0;
    }
    RenderList_UpdateView(self);
    {
        const Vec_01fff010 *at = &self->view.at;
        const Vec_01fff010 *up = &self->view.up;
        const Vec_01fff010 *eye = &self->view.eye;
        LookAt_01fff010(eye, up, at);
    }
    Norm_01fff010((s32 *)&up, &un, (s32 *)&gRenderList->view.up);
    gCameraBasis.r[1] = up;
    {
        Scene_01fff010 *s = gRenderList;
        Sub_01fff010((s32 *)&diff, (s32 *)&s->view.at, (s32 *)&s->view.eye);
    }
    Norm_01fff010((s32 *)&dir, &dn, (s32 *)&diff);
    gCameraBasis.r[2] = dir;
    VEC_CrossProduct(&gCameraBasis.r[1], &gCameraBasis.r[2], &gCameraBasis.r[0]);
    Ortho_01fff010(&gCameraBasis, &a1, &b1, &t11, &t21);
    gCameraBasisUpright = gCameraBasis;
    Set_01fff010((s32 *)&yaxis, 0, 0x1000, 0);
    gCameraBasisUpright.r[1] = yaxis;
    Ortho_01fff010(&gCameraBasisUpright, &a2, &b2, &t12, &t22);
    Display_UpdateProjection(gDisplay);
    if (gSceneLight != NULL) {
        SceneLight_Apply(gSceneLight);
    }
    MTX_Copy43To44_(&data_027e00f0, &view44);
    MTX_Concat44(&view44, &data_027e00a4, &clip);
    Frustum_FromClipMatrix(self->planes, &clip, 1);
    for (layer = 0; layer < 4; layer++) {
        if (self->enabled[layer]) {
            count = self->counts[layer];
            if (count != 0 && kLayerBeginFuncs[layer] != NULL) {
                kLayerBeginFuncs[layer]();
            }
            for (i = count - 1; i >= 0; i--) {
                e = self->items[layer][i];
                if (e->f4 && (e->f8 < 0 || self->groups[e->f8])) {
                    if (!e->GetBounds(&pos, &radius, &range)) {
                        e->Draw(n, 0);
                        if (e->fe == 2) {
                            SceneLight_Apply(gSceneLight);
                        }
                    } else if (Visible_01fff010(self->planes, &pos, radius, range, &depth)) {
                        e->Draw(n, depth);
                        if (e->fe == 2) {
                            SceneLight_Apply(gSceneLight);
                        }
                    }
                }
            }
            if (count != 0 && kLayerEndFuncs[layer] != NULL) {
                kLayerEndFuncs[layer]();
            }
        }
    }
    self->f0 = 0;
}

#pragma thumb reset
