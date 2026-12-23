#include <nitro/types.h>
#include "engine/Graphics/RenderList.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Graphics/Display.h"
#include "engine/Sprite/SpriteRenderer.h"
#include "game/AI/AiController.h"
#include "game/Main/MainLoop.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_sincos.h"

typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Mtx_02039c84 Mtx_02039c84;
typedef struct Pad_02039c84 Pad_02039c84;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;

struct Mtx_02039c84 { Vec_02039c84 r[3]; };

struct Pad_02039c84 {
    s32 key[15];    /* 0x00 */
    s32 touchX;     /* 0x3c */
    s32 touchY;     /* 0x40 */
};

#pragma thumb on

RenderList *RenderList_ctor(RenderList *self) {
    self->debugCameraMode = 0;
    self->debugYaw = 0;
    self->debugPitch = 0;
    self->paused = 0;
    self->unk_2060 = 0;
    self->unk_2064 = 0;
    self->unk_2068 = 0;
    self->unk_2078 = 0;
    self->unk_207c = 0x1000;
    self->unk_2080 = 0;
    self->unk_206c = 0x1000;
    self->unk_2070 = 0x1000;
    self->unk_2074 = 0x1000;
    self->debugPos.x = 0;
    self->debugPos.y = 0;
    self->debugPos.z = 0;
    self->fovy = gDisplay->fovy;
    self->view.eye.x = 0;
    self->view.eye.y = 0;
    self->view.eye.z = 0;
    self->view.at.x = 0;
    self->view.at.y = 0;
    self->view.at.z = 0x1000;
    self->view.up.x = 0;
    self->view.up.y = 0x1000;
    self->view.up.z = 0;
    RenderList_Clear(self, 1);
    return self;
}

/* self->counts[l], spelled with l scaled by hand: the plain member access
 * colours the inner loop's address and counter registers differently. */
#define COUNT(self, l) (*(s32 *)((u8 *)(self) + (l) * 4 + 0x2004))

void RenderList_Clear(RenderList *self, s32 keep) {
    s32 l;
    s32 i;
    s32 j;
    for (l = 0; l < 4; l++) {
        if (keep == 0) {
            for (i = 0; i < COUNT(self, l); i++) {
                self->items[l][i]->listIndex = -1;
            }
        }
        self->counts[l] = 0;
        self->layerEnabled[l] = 1;
    }
    for (j = 0; j < 0x20; j++) {
        self->sectionVisible[j] = 1;
    }
    self->paused = 0;
    (*(u8 *)&self->debugCameraDisabled) = 0;
}

void RenderList_Add(s32 p0, u8 *p1, s32 p2) {
    *(u32 *)((u8 *)(((s32)p0 + ((s32)p2 << 0xb)) + (*(u32 *)((u8 *)((u8 *)p0 + 0x2004) + ((s32)p2 << 2)) << 2)) + 0x4) = (u32)p1;
    *(u8 *)((u8 *)p1 + 0xf) = p2;
    *(u16 *)((u8 *)p1 + 0xc) = *(u32 *)((u8 *)((u8 *)p0 + 0x2004) + ((s32)p2 << 2));
    *(u32 *)((u8 *)((u8 *)p0 + 0x2004) + ((s32)p2 << 2)) = (*(u32 *)((u8 *)((u8 *)p0 + 0x2004) + ((s32)p2 << 2)) + 0x1);
}

/* Swap-remove: the last item of the list takes the slot of `item`. */
void RenderList_RemoveUnchecked(RenderList *self, Drawable *item) {
    s32 l = item->layer;
    s32 idx = item->listIndex;
    s32 n = self->counts[l] - 1;
    self->items[l][idx] = self->items[l][n];
    self->items[l][idx]->listIndex = idx; /* re-read: a `last` local reorders the row address */
    self->counts[l]--;
    item->listIndex = -1;
}

/* removes o from its render list: the last item of that list takes its place */
void RenderList_Remove(RenderList *self, Drawable *o) {
    s32 idx = o->listIndex;
    if (idx >= 0) {
        int l = o->layer;
        (self->items[l][idx] = self->items[l][(u32)(self->counts[l] - 1)])->listIndex = idx;
        self->counts[l]--;
        o->listIndex = -1;
    }
}

void RenderList_SetLayer(RenderList *m, Drawable *o, int list) {
    s32 idx = o->listIndex;
    int cur = o->layer;
    if (list != cur) {
        (m->items[cur][idx] = m->items[cur][(u32)(m->counts[cur] - 1)])->listIndex = idx;
        m->counts[cur]--;
        m->items[list][m->counts[list]] = o;
        o->layer = list;
        o->listIndex = m->counts[list];
        m->counts[list]++;
    }
}

void RenderList_OnAsyncDrawDone(void) {
    *(u32 *)sAsyncDrawBusy = 0;
}

#pragma thumb reset

static inline fx32 FxMul_02039c84(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Set_02039c84(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline BOOL Held_02039c84(int pad, int k)
{
    Pad_02039c84 *p = (Pad_02039c84 *)gPad;
    if ((pad == 0 && ((s32 (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) || (!((s32 (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 2) && pad != 0)) {
        return FALSE;
    }
    if (p->key[k] != 0) {
        return TRUE;
    }
    return FALSE;
}

static inline s32 TouchX_02039c84(int pad)
{
    Pad_02039c84 *p = (Pad_02039c84 *)gPad;
    if ((pad == 0 && ((s32 (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) || (!((s32 (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 2) && pad != 0)) {
        return -1;
    }
    return p->touchX;
}

static inline s32 TouchY_02039c84(int pad)
{
    Pad_02039c84 *p = (Pad_02039c84 *)gPad;
    if ((pad == 0 && ((s32 (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) || (!((s32 (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 2) && pad != 0)) {
        return -1;
    }
    return p->touchY;
}

static inline void AddEq_02039c84(Vec_02039c84 *a, const Vec_02039c84 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void SubEq_02039c84(Vec_02039c84 *a, const Vec_02039c84 *b)
{
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

#define MUL_02039c84(a, b) ((fx32)(((u64)(s64)(a) * (u64)(s64)(b) + 0x800ULL) >> 12))

static inline void Scale_02039c84(s32 *out, const Vec_02039c84 *v, fx32 s)
{
    Set_02039c84(out, MUL_02039c84(v->x, s), MUL_02039c84(v->y, s), MUL_02039c84(v->z, s));
}

static inline void Add_02039c84(s32 *out, const Vec_02039c84 *a, const Vec_02039c84 *b)
{
    Set_02039c84(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void ScaleN_02039c84(s32 *out, s32 x, s32 y, s32 z, fx32 s)
{
    out[0] = FxMul_02039c84(x, s);
    out[1] = FxMul_02039c84(y, s);
    out[2] = FxMul_02039c84(z, s);
}

static inline void NegN_02039c84(s32 *out, s32 x, s32 y, s32 z)
{
    out[0] = -x;
    out[1] = -y;
    out[2] = -z;
}

static inline void Neg_02039c84(s32 *out, const Vec_02039c84 *v)
{
    Set_02039c84(out, -v->x, -v->y, -v->z);
}

static inline BOOL Probe_02039c84(Vec_02039c84 *pos, Vec_02039c84 *start, RayHit *hit)
{
    s32 idx = Track_FindNearestPathNode(gTrack, (Vec_020339e8 *)pos);
    Vec_02039c84 dir;
    Vec_02039c84 sc;
    s16 *n;
    s32 nz, ny, nx;
    n = gTrack->path->nodes[idx].up;
    nx = n[0];
    ny = n[1];
    nz = n[2];
    ScaleN_02039c84((s32 *)&sc, nx, ny, nz, kDebugCameraProbeHeight);
    Add_02039c84((s32 *)start, &(*(Vec_02039c84 *)&gTrack->path->nodes[idx].pos), &sc);
    NegN_02039c84((s32 *)&dir, nx, ny, nz);
    return Track_Raycast((World_01ffe080_Track_Raycast *)gTrack, (const Vec_01ffe080 *)start, (const Vec_01ffe080 *)&dir, 1, (Hit_01ffe080_Track_Raycast *)hit, 0x14000);
}

#pragma thumb on
/* The pad index stays in a register: it is compared at run time although it is constant. */
#pragma opt_propagation off
void RenderList_UpdateView(Cam_02039c84 *self)
{
    Mtx_02039c84 m;
    Mtx_02039c84 my;
    Mtx_02039c84 mx;
    Vec_02039c84 fwd;
    Vec_02039c84 up;
    Vec_02039c84 right;
    Vec_02039c84 start;
    RayHit hit;
    s32 x, y;
    int pad;
    s32 scale;
    fx32 speed;
    fx32 s, c;

    if (self->f0) {
        return;
    }
    pad = 2;
    if (self->mode == 1) {
        x = TouchX_02039c84(pad);
        y = TouchY_02039c84(pad);
        if (x >= 0 && y >= 0) {
            if (sDebugCameraTouchReleased) {
                sDebugCameraLastTouchX = x;
                sDebugCameraLastTouchY = y;
                sDebugCameraTouchReleased = 0;
            }
            scale = 0x20;
            if (Held_02039c84(pad, 6)) {
                scale = 0x40;
            }
            {
                s32 a = self->yaw - (x - sDebugCameraLastTouchX) * scale;
                s32 ly = sDebugCameraLastTouchY;
                self->yaw = a;
                self->pitch -= (y - ly) * scale;
            }
        } else {
            sDebugCameraTouchReleased = 1;
        }
        sDebugCameraLastTouchX = x;
        sDebugCameraLastTouchY = y;
        if (Held_02039c84(pad, 0)) {
            Vec_02039c84 t;
            Set_02039c84((s32 *)&t, 0, 0x1000, 0);
            AddEq_02039c84(&self->pos, &t);
        }
        if (Held_02039c84(pad, 1)) {
            Vec_02039c84 t;
            Set_02039c84((s32 *)&t, 0, 0x1000, 0);
            SubEq_02039c84(&self->pos, &t);
        }
        if (Held_02039c84(pad, 2)) {
            self->fovy -= 8;
        }
        if (Held_02039c84(pad, 3)) {
            self->fovy += 8;
        }
        c = (fx32)(FX_CosFx64c(self->yaw) >> 20);
        s = (fx32)(FX_SinFx64c(self->yaw) >> 20);
        MTX_RotY33_((fx32 *)&my, s, c);
        c = (fx32)(FX_CosFx64c(self->pitch) >> 20);
        s = (fx32)(FX_SinFx64c(self->pitch) >> 20);
        MTX_RotX33_((u8 *)&mx, s, c);
        MTX_Concat33((const Mtx33_020ccb70 *)&mx, (const Mtx33_020ccb70 *)&my, (Mtx33_020ccb70 *)&m);
        Neg_02039c84((s32 *)&fwd, &m.r[2]);
        Set_02039c84((s32 *)&up, m.r[1].x, m.r[1].y, m.r[1].z);
        Set_02039c84((s32 *)&right, m.r[0].x, m.r[0].y, m.r[0].z);
        if (Held_02039c84(pad, 6)) {
            speed = 0x40000;
        } else if (Held_02039c84(pad, 7)) {
            speed = 0x800;
        } else {
            speed = 0x8000;
        }
        if (Held_02039c84(pad, 9)) {
            Vec_02039c84 t;
            Scale_02039c84((s32 *)&t, &right, speed);
            SubEq_02039c84(&self->pos, &t);
        }
        if (Held_02039c84(pad, 10)) {
            Vec_02039c84 t;
            Scale_02039c84((s32 *)&t, &right, speed);
            AddEq_02039c84(&self->pos, &t);
        }
        if (Held_02039c84(pad, 11)) {
            Vec_02039c84 t;
            Scale_02039c84((s32 *)&t, &fwd, speed);
            AddEq_02039c84(&self->pos, &t);
        }
        if (Held_02039c84(pad, 12)) {
            Vec_02039c84 t;
            Scale_02039c84((s32 *)&t, &fwd, speed);
            SubEq_02039c84(&self->pos, &t);
        }
        {
            fx32 ax = fwd.x + self->pos.x;
            fx32 ay = fwd.y + self->pos.y;
            fx32 az = fwd.z + self->pos.z;
            fwd.x = ax;
            fwd.y = ay;
            fwd.z = az;
        }
        self->view.eye.x = self->pos.x;
        self->view.eye.y = self->pos.y;
        self->view.eye.z = self->pos.z;
        self->view.up.x = up.x;
        self->view.up.y = up.y;
        self->view.up.z = up.z;
        self->view.at.x = fwd.x;
        self->view.at.y = fwd.y;
        self->view.at.z = fwd.z;
        {
            Display *p = gDisplay;
            p->fovy = self->fovy;
            Display_UpdateProjection(p);
        }
        if ((*(void * *)&gRace) != NULL && gTrack != NULL) {
            if (Probe_02039c84(&self->pos, &start, &hit)) {
                Track_SetVisibleSection((UnkStruct_02033168 *)gTrack, hit.section);
            }
        }
    } else if (self->mode == 0) {
        self->view.eye.x = self->game.eye.x;
        self->view.eye.y = self->game.eye.y;
        self->view.eye.z = self->game.eye.z;
        self->view.up.x = self->game.up.x;
        self->view.up.y = self->game.up.y;
        self->view.up.z = self->game.up.z;
        self->view.at.x = self->game.at.x;
        self->view.at.y = self->game.at.y;
        self->view.at.z = self->game.at.z;
    }
}
#pragma opt_propagation reset

void RenderList_BeginSpriteLayer(void) {
    SpriteRenderer_Begin();
}

void RenderList_EndSpriteLayer(void) {
    SpriteRenderer_End();
}

#pragma thumb reset

