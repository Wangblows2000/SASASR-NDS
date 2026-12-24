// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#include "dc_frustum.h"
static DcFrustum sFrustum;
#define STEPS(e, n) LocalSplit_StepsFor(e, n)   /* two views: animate once per frame */

/* The sky with its translucent clouds is the first item of layer 1 and so was drawn last. The DS keeps
 * no depth for clear pixels, the PVR does: the clear corners of a translucent object would cut a hole
 * into the clouds. So the sky comes first here. Returns its index, -1 without one. */
struct Track;
extern struct Track *gTrack;
static int find_sky(void *const *items, int count)
{
    int i = -1;
    if (gTrack != 0) {
        void *sky = *(void **)((u8 *)gTrack + 0x194);   /* Track.distantObjects */
        for (i = count - 1; i >= 0 && items[i] != sky; i--) {}
    }
    return i;
}
#define ITEM(i) ((sky) < 0 ? (i) : (i) == count - 1 ? sky : (i) >= sky ? (i) + 1 : (i))
#else
#define STEPS(e, n) (n)
#define ITEM(i) (i)
#endif

typedef struct D11c_01fff010 D11c_01fff010;
typedef struct Display Display;
typedef struct Mtx33_01fff010 Mtx33_01fff010;
typedef struct Mtx43_01fff010 Mtx43_01fff010;
typedef struct Mtx44_01fff010 Mtx44_01fff010;
typedef struct Pad_01fff010 Pad_01fff010;
typedef struct Plane Plane;
typedef struct VecFx32 VecFx32;
typedef struct View_01fff010 View_01fff010;

typedef s32 fx32;

struct VecFx32 {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
    /* 008 */ fx32 z;
};

struct Display {
    /* 000 */ u32 unk_00;
    /* 004 */ s32 polygonId;  /* counter: 14 at the start of a frame, +1 for each translucent object, used modulo 3f */
    /* 008 */ fx32 fovy;  /* angle in radians; its sine and cosine go straight to the projection function, so it is half of the full angle */
    /* 00c */ u8 pad_c[0x8];
    /* 014 */ u8 unk_14;  /* read by Display_EndFrame in dual screen mode only */
    /* 015 */ u8 pad_15[0x3];
    /* 018 */ s32 vblankCount;  /* set to -1 by Display_EndFrame when unk_14 was set */
    /* 01c */ s64 frameTick;
    /* 024 */ fx32 nearClip;
    /* 028 */ fx32 farClip;
    /* 02c */ s32 polygonCount;  /* of the last frame */
    /* 030 */ s32 vertexCount;
};

struct Plane {
    /* 000 */ fx32 nx;
    /* 004 */ fx32 ny;
    /* 008 */ fx32 nz;
    /* 00c */ fx32 d;
};

struct Mtx33_01fff010 {
    VecFx32 r[3];
};

struct Mtx43_01fff010 {
    fx32 m[12];
};

struct Mtx44_01fff010 {
    fx32 m[16];
};

struct View_01fff010 {
    VecFx32 eye;
    VecFx32 at;
    VecFx32 up;
};

struct Pad_01fff010 {
    s32 key[15];
};

struct D11c_01fff010 {
    u8 pad0[0x44];
    VecFx32 f44;
    VecFx32 f50;
    VecFx32 f5c;
    u32 f68;
};

/* Drawable registered in a layer list. */
struct Ent_01fff010 {
    virtual void v0();
    virtual void v1();
    virtual void Draw(s32 ticks, fx32 depth);
    virtual void v3();
    virtual void v4();
    virtual BOOL GetBounds(VecFx32 *pos, fx32 *radius, fx32 *range);
    u8 f4;                  /* 0x04: visible */
    u8 pad5[3];
    s32 f8;                 /* 0x08: group, -1 for none */
    s16 fc;                 /* 0x0c: index in the list */
    u8 fe;                  /* 0x0e: light mode */
};

struct Scene_01fff010_RenderList_Draw {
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
    VecFx32 pos;               /* 0x2090 */
    u8 f209c;                       /* 0x209c: paused */
    u8 pad209d[3];
    Plane planes[5];       /* 0x20a0 */
};

extern "C" {
extern Pad_01fff010 *gPad;
extern void *gDebugMenu;
extern Display *gDisplay;
extern D11c_01fff010 data_027e011c;
extern Mtx43_01fff010 data_027e00f0;
extern Mtx44_01fff010 data_027e00a4;
extern Scene_01fff010_RenderList_Draw *gRenderList;
extern Mtx33_01fff010 gCameraBasis;
extern Mtx33_01fff010 gCameraBasisUpright;
extern void *gSceneLight;
extern void (*kLayerBeginFuncs[4])(void);
extern void (*kLayerEndFuncs[4])(void);

s32 DebugMenu_IsPadEnabled(void *, s32);
void RenderList_UpdateView(Scene_01fff010_RenderList_Draw *self);
void MTX_LookAt(const VecFx32 *cam, const VecFx32 *up, const VecFx32 *at, Mtx43_01fff010 *m);
void VEC_Normalize(const VecFx32 *a, VecFx32 *b);
void VEC_CrossProduct(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
void Display_UpdateProjection(Display *p);
void SceneLight_Apply(void *light);
void MTX_Copy43To44_(const Mtx43_01fff010 *src, Mtx44_01fff010 *dst);
void MTX_Concat44(const Mtx44_01fff010 *a, const Mtx44_01fff010 *b, Mtx44_01fff010 *ab);
void Frustum_FromClipMatrix(Plane *out, const Mtx44_01fff010 *m, u8 normalize);
fx32 Plane_GetDistance(const Plane *p, const VecFx32 *v);
void RenderList_Draw(Scene_01fff010_RenderList_Draw *self, s32 n);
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

static inline void Shr3_01fff010(VecFx32 *d, const s32 *v)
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

static inline void LookAt_01fff010(const VecFx32 *eye, const VecFx32 *up, const VecFx32 *at)
{
    Shr3_01fff010(&data_027e011c.f44, (s32 *)eye);
    Copy_01fff010((s32 *)&data_027e011c.f50, (s32 *)up);
    Shr3_01fff010(&data_027e011c.f5c, (s32 *)at);
    MTX_LookAt(&data_027e011c.f44, up, &data_027e011c.f5c, &data_027e00f0);
}

static inline void Norm_01fff010(s32 *out, VecFx32 *t, const s32 *v)
{
    Copy_01fff010((s32 *)t, v);
    VEC_Normalize(t, t);
    Copy_01fff010(out, (s32 *)t);
}

static inline void Ortho_01fff010(Mtx33_01fff010 *m, VecFx32 *a, VecFx32 *b, VecFx32 *t1, VecFx32 *t2)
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

static inline BOOL Visible_01fff010(const Plane *planes, const VecFx32 *pos, fx32 radius, fx32 range, fx32 *depth)
{
    VecFx32 t;
    s32 i;
    fx32 d;
    Set_01fff010((s32 *)&t, pos->x >> 3, pos->y >> 3, pos->z >> 3);
    radius >>= 3;
#ifdef PLATFORM_DC
    i = DcFrustum_Test(&sFrustum, (const s32 *)&t, radius);
    if (i < 0) {
        return FALSE;
    }
    if (i > 0) {
        d = Plane_GetDistance(&planes[0], &t);
    } else
#endif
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

void RenderList_Draw(Scene_01fff010_RenderList_Draw *self, s32 n)
{
    Mtx44_01fff010 view44;
    Mtx44_01fff010 clip;
    VecFx32 pos;
    VecFx32 a2, b2, t12, t22;
    VecFx32 a1, b1, t11, t21;
    VecFx32 dn;
    VecFx32 un;
    VecFx32 yaxis;
    VecFx32 diff;
    VecFx32 dir;
    VecFx32 up;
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
        const VecFx32 *at = &self->view.at;
        const VecFx32 *up = &self->view.up;
        const VecFx32 *eye = &self->view.eye;
        LookAt_01fff010(eye, up, at);
    }
    Norm_01fff010((s32 *)&up, &un, (s32 *)&gRenderList->view.up);
    gCameraBasis.r[1] = up;
    {
        Scene_01fff010_RenderList_Draw *s = gRenderList;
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
#ifdef PLATFORM_DC
    DcFrustum_Set(&sFrustum, (const s32 *)self->planes);
    for (layer = gLocalFirstLayer; layer <= gLocalLastLayer; layer++) {
#else
    for (layer = 0; layer < 4; layer++) {
#endif
        if (self->enabled[layer]) {
            count = self->counts[layer];
            if (count != 0 && kLayerBeginFuncs[layer] != NULL) {
                kLayerBeginFuncs[layer]();
            }
#ifdef PLATFORM_DC
            int sky = layer == 1 ? find_sky((void *const *)self->items[layer], count) : -1;
#endif
            for (i = count - 1; i >= 0; i--) {
                e = self->items[layer][ITEM(i)];
#ifdef PLATFORM_DC
                if (i > 1) {
                    __builtin_prefetch(self->items[layer][i - 2]);
                }
#endif
                if (e->f4 && (e->f8 < 0 || self->groups[e->f8])) {
                    if (!e->GetBounds(&pos, &radius, &range)) {
                        e->Draw(STEPS(e, n), 0);
                        if (e->fe == 2) {
                            SceneLight_Apply(gSceneLight);
                        }
                    } else if (Visible_01fff010(self->planes, &pos, radius, range, &depth)) {
                        e->Draw(STEPS(e, n), depth);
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
