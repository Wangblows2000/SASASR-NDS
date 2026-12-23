// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudMinimap.h"
#ifdef PLATFORM_DC
#include "dc_minimap.h"
#endif
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Resource/ResourceManager.h"
#include "engine/Sprite/Sprite.h"
#include "game/HUD/MinimapBackground.h"
#include "game/HUD/MinimapItem.h"
#include "game/Items/Projectile.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/Racer/RacerAnimator.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/math/qsort.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct Ent_0200ccec Ent_0200ccec;
typedef struct Lst_0200ccec Lst_0200ccec;
typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkG_0200d004 UnkG_0200d004;
typedef struct UnkPos_0200d004 UnkPos_0200d004;

struct UnkG_0200d004 {
    u8 pad0[0xb0c];
    s32 fb0c;
};

struct UnkPos_0200d004 {
    u8 pad0[4];
    fx32 f4;
    u8 pad8[4];
    fx32 fc;
};

struct Ent_0200ccec {
    u8 pad[0x1c];
    s32 f1c;
    u8 pad20[8];
};

struct Lst_0200ccec {
    s32 idx;
    u8 pad4[8];
    Ent_0200ccec *ents;
};

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);
extern "C" void *_Znam(u32 size);
extern "C" void *_Znwm(u32 size);

#pragma thumb on

UnkStruct_0200c834 *Minimap_ctor(UnkStruct_0200c834 *p) {
    p->count = 0;
    p->cap = 24;
    p->items = (void **)_Znam(p->cap * sizeof(void *));
    p->f18 = 0;
    p->f0[0] = 0;
    p->f0[1] = 0;
    p->f0[2] = 0;
    p->f0[3] = 0;
    p->f0[4] = 0;
    p->f0[5] = 0;
    return p;
}

s32 Minimap_dtor(u8 *p0) {
    _ZdaPv((void *)*(u32 *)((u8 *)p0 + 0x24));
    *(u32 *)((u8 *)p0 + 0x24) = 0;
    return (s32)p0;
}

#pragma thumb reset

#define IDX_0200c870(deg) ((u16)(((u64)(s64)(deg) * 0xb60b60b60bULL + 0x80000000000ULL) >> 44))
#define FXC_0200c870(x) ((fx32)(((x) > 0) ? ((x) * 4096 + 0.5f) : ((x) * 4096 - 0.5f)))

static inline void Spin_0200c870(Item_0200c870 *it)
{
    Sprite *n = it->n;
    s32 a = n->rotation;
    u8 *p = (u8 *)it->c;
    if (*(s32 *)(p + 0x908) != 0 || *(s32 *)(p + 0x95c) > 0 || *(s32 *)(p + 0x960) > 0 ||
        *(s32 *)(p + 0x964) > 0 || *(s32 *)(p + 0x954) > 0 || a != 0) {
        a = (u16)(a + 0x400);
    }
    n->rotation = a;
}

static inline void Set_0200c870(Sprite *n, fx32 x, fx32 y)
{
    n->x = x;
    n->y = y;
}

static inline fx32 Dot_0200c870(fx32 x, fx32 z, fx32 a, fx32 b)
{
    return FX_Mul(x, a) + FX_Mul(z, b);
}

static inline fx32 DotV_0200c870(Vec_0200c870 *v, fx32 a, fx32 b)
{
    return Dot_0200c870(v->x, v->z, a, b);
}

/* sin/cos come in as s16 (straight from the sine table) */
static inline void RotXZ_0200c870(fx32 x, fx32 z, s16 s, s16 c, fx32 *a, fx32 *b)
{
    *a = Dot_0200c870(x, z, c, s);
    *b = Dot_0200c870(x, z, -s, c);
}

static inline void Rot_0200c870(Self_0200c870 *self, Vec_0200c870 *v, fx32 *ox, fx32 *oy, s16 s, s16 c)
{
    fx32 a = DotV_0200c870(v, c, s);
    fx32 b = DotV_0200c870(v, -s, c);
    *ox = ((fx32 (*)(fx32, fx32))FX_Div)(a, self->f4) - self->fc;
    *oy = self->f10 + ((fx32 (*)(fx32, fx32))FX_Div)(b, self->f8);
}

static inline void Scr_0200c870(fx32 *x, fx32 *y, fx32 scale, fx32 tx, fx32 ty)
{
    *x = tx - *x;
    *y = ty - *y;
    *x = FX_Mul(scale, -*x);
    *y = FX_Mul(scale, -*y);
}

#pragma thumb on

void Minimap_PlaceIcons(Self_0200c870 *self, fx32 scale, fx32 tx, fx32 ty, BOOL flag)
{
    s32 i;
    fx32 x;
    fx32 z;
    fx32 m0;
    fx32 m2;
    u16 idx;
    fx32 px;
    fx32 py;
    fx32 nx;
    fx32 ny;
    Item_0200c870 *it;
    Sprite *n;

    for (i = 0; i < self->count; i++) {
        if (self->items[i]->active) {
            it = self->items[i];
            if (it->type == 6) {
                x = it->c->f20->x;
                z = it->c->f20->z;
            } else {
                x = it->c->pos.x;
                z = it->c->pos.z;
            }
            idx = IDX_0200c870(self->f14);
            RotXZ_0200c870(x, z, FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1], &m0, &m2);
            px = ((fx32 (*)(fx32, fx32))FX_Div)(m0, self->f4) - self->fc;
            py = self->f10 + ((fx32 (*)(fx32, fx32))FX_Div)(m2, self->f8);
#ifdef PLATFORM_DC
            if (!flag) {
                dc_minimap_place(&px, &py);
                if (self->items[i]->type == 2) {
                    Spin_0200c870(self->items[i]);
                }
                self->items[i]->n->x = px;
                self->items[i]->n->y = py;
                continue;
            }
#endif
            if (flag) {
                px -= 0x37000;
                py += 0xe000;
            } else {
                px += 0x2000;
                py -= 0x38000;
            }
            if (!flag) {
                Scr_0200c870(&px, &py, scale, tx, ty);
            }
            nx = px + 0x80000;
            ny = py + 0x120000;
            if (!flag) {
                ny += FXC_0200c870(kMinimapScrollViewOffsetY);
            }
            if (self->items[i]->type == 2) {
                Spin_0200c870(self->items[i]);
            }
            n = self->items[i]->n;
            n->x = nx;
            n->y = ny;
        }
    }
    if (self->head != NULL && self->head->sprite != NULL) {
        if (flag) {
            Obj_0200c870 *o = (Obj_0200c870 *)self->head->owner;
            idx = IDX_0200c870(self->f14);
            Rot_0200c870(self, &o->pos, &px, &py, FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1]);
            Set_0200c870(self->head->sprite, px + 0x49000, py + 0x12e000);
        } else {
#ifdef PLATFORM_DC
            Obj_0200c870 *o = (Obj_0200c870 *)self->head->owner;
            idx = IDX_0200c870(self->f14);
            Rot_0200c870(self, &o->pos, &px, &py, FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1]);
            dc_minimap_place(&px, &py);
            Set_0200c870(self->head->sprite, px, py);
#else
            Set_0200c870(self->head->sprite, 0x80000, 0x138000);
#endif
        }
        Spin_0200c870((Item_0200c870 *)self->head);
    }
}

s32 Minimap_CompareItems(UnkStruct_0200cb44 **pa, UnkStruct_0200cb44 **pb) {
    UnkStruct_0200cb44 *a = *pa;
    UnkStruct_0200cb44 *b = *pb;
    s32 db;
    s32 da;
    s32 ref;

    if ((a->state == 1 || a->state == 2) && a->ctx->sub->unk114 != 0) {
        return -1;
    }
    if ((b->state == 1 || b->state == 2) && b->ctx->sub->unk114 != 0) {
        return 1;
    }
    if (a->state == 7) {
        return -1;
    }
    if (b->state == 7) {
        return 1;
    }
    da = 0;
    ref = (*(*(UnkStruct_0200cb44 ** *)&gMinimap))->ctx->dist;
    db = 0;
    if (a->state == 2) {
        da = a->ctx->dist - ref;
    }
    if (b->state == 2) {
        db = b->ctx->dist - ref;
    }
    if (da < 0) {
        da = -da;
    }
    if (db < 0) {
        db = -db;
    }
    if (da > db) {
        return 1;
    }
    if (da == db) {
        if (a > b) {
            return 1;
        }
        return -1;
    }
    return -1;
}

void Minimap_Draw(Minimap *p) {
    s32 i;
    MinimapItem *it;
    if (p->localItem != NULL && p->localItem->sprite != NULL) {
        Sprite_Draw((Obj_0203d2ec *)p->localItem->sprite);
    }
    if (p->count > 0) {
        ((void (*)(void *, s32, s32, void *, s32))MATH_QSort)(p->items, p->count, 4, (void *)Minimap_CompareItems, 0);
        for (i = 0; i < p->count; i++) {
            /* byte offset kept in the result pointer: gives ldr [base, offset] order */
            it = (MinimapItem *)(i << 2);
            it = *(MinimapItem **)((u32)p->items + (u32)it);
            if (it->isActive) {
                Sprite *o = it->sprite;
                s32 x = o->x;
                s32 y = o->y;
                if (x >= 0 && x <= 0x100000) {
                    if (it->type != 7) {
                        if (y >= 0xd0000 && y <= 0x180000 && o != NULL) {
                            Sprite_Draw((Obj_0203d2ec *)o);
                        }
                    } else {
                        if (y >= 0xd9000 && y <= 0x180000 && o != NULL) {
                            Sprite_Draw((Obj_0203d2ec *)o);
                        }
                    }
                }
            }
        }
    }
}

void Minimap_AddItem(u8 *p0, u8 *p1) {
    if (*(u32 *)((u8 *)p1 + 0x4) == 1) {
        *(u32 *)p0 = (u32)p1;
        return;
    }
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x1c) + 0x1);
    *(u32 *)((u8 *)p0 + 0x1c) = t0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x24) + ((t0 - 0x1) << 2)) = (u32)p1;
}

void Minimap_RemoveItem(Minimap *list, MinimapItem *item) {
    s32 i;
    if (item->type == 1) {
        list->localItem = (MinimapItem *)NULL;
        return;
    }
    for (i = 0; i < list->count; i++) {
        if (list->items[i] == item) {
            if (--list->count != 0) {
                list->items[i] = list->items[list->count];
            }
            return;
        }
    }
}

static inline NameHash MkHash_0200ccec(const char *s)
{
    NameHash h;
    h.hash = NameHash_FromString(&h, (const s8 *)s);
    return h;
}

static inline void SetMgr_0200ccec(Minimap *g, s32 x, s32 y, fx32 w, fx32 h, s32 f14)
{
    g->scaleX = x;
    g->scaleY = y;
    g->offsetX = w;
    g->offsetY = h;
    g->angle = f14;
}

#define FXC_0200ccec(x) ((fx32)((x) > 0 ? (x) * 4096 + 0.5f : (x) * 4096 - 0.5f))

Self_0200ccec *HudMinimap_ctor(Self_0200ccec *self, s32 a, u8 b)
{
    Rect_0200ccec *r;
    void *p;
    s32 hgt;
    fx32 fh;
    fx32 fw;

    self->vtbl = HudMinimap_vtable;
    MinimapItem_ctor((u8 *)&self->sub);
    self->f4c = 0;
    self->f7 = b;
    {
    char buf[0x40] = {0};
    gHeapUseTemp = 1;
    {
        s32 v = *(volatile s32 *)&(*(Lst_0200ccec * *)&gTrackTable)->ents[(*(Lst_0200ccec * *)&gTrackTable)->idx].f1c;
        OS_SPrintf(buf, data_02103a64, a, v);
    }
    ResourceManager_LoadPackage(gResourceManager, MkHash_0200ccec(data_02103a7c), buf);
    r = (Rect_0200ccec *)ResourceManager_GetResource(gResourceManager, MkHash_0200ccec(data_02103a7c), MkHash_0200ccec(data_02103a84));
    if (r) {
        self->r.a = r->a;
        self->r.b = r->b;
        self->r.c = r->c;
        self->r.d = r->d;
        self->r.e = r->e;
    }
    ResourceManager_ReleaseResource(gResourceManager, MkHash_0200ccec(data_02103a7c), MkHash_0200ccec(data_02103a84));
    ResourceManager_UnloadPackage(gResourceManager, MkHash_0200ccec(data_02103a7c));
    gHeapUseTemp = 0;
    }
    p = _Znwm(0x28);
    if (p) {
        p = MinimapBackground_ctor((MinimapBackground *)p, a, 2, 0x100, 0x100, 0x1000);
    }
    self->f30 = p;
    hgt = self->r.e;
    fh = FXC_0200ccec(self->r.d);
    fw = FXC_0200ccec(self->r.c);
    SetMgr_0200ccec(gMinimap, self->r.a, self->r.b, fw, fh, hgt);
    MinimapItem_Init(&self->sub, 7, 0, (s32)data_02103a98);
    {
        Minimap *g = gMinimap;
        if (self->sub.type == 1) {
            g->localItem = &self->sub;
        } else {
            g->items[(u32)(++g->count - 1)] = &self->sub;
        }
    }
    return self;
}

static inline void ListRemove(Minimap *list, MinimapItem *item) {
    s32 i;
    if (item->type == 1) {
        list->localItem = (MinimapItem *)NULL;
        return;
    }
    for (i = 0; i < list->count; i++) {
        if (list->items[i] == item) {
            if (--list->count != 0) {
                list->items[i] = list->items[list->count];
            }
            return;
        }
    }
}

HudMinimap *HudMinimap_dtor(HudMinimap *p) {
    void *obj;
    p->unk_0 = HudMinimap_vtable;
    obj = p->background;
    if (obj != NULL) {
        MinimapBackground_dtor((MinimapBackground *)obj);
        _ZdlPv(obj);
    }
    ListRemove(gMinimap, &p->allStarItem);
    MinimapItem_dtor((u8 *)&p->allStarItem);
    return p;
}

HudMinimap *HudMinimap_deletingDtor(HudMinimap *p) {
    void *obj;
    p->unk_0 = HudMinimap_vtable;
    obj = p->background;
    if (obj != NULL) {
        MinimapBackground_dtor((MinimapBackground *)obj);
        _ZdlPv(obj);
    }
    ListRemove(gMinimap, &p->allStarItem);
    MinimapItem_dtor((u8 *)&p->allStarItem);
    _ZdlPv(p);
    return p;
}

struct UnkStruct_0200cf84 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    u8 pad4[0x2c];
    void *obj;
};

extern "C" {

void HudMinimap_Enter(UnkStruct_0200cf84 *p) {
    Minimap *list;
    s32 i;
    if (p->obj != NULL) {
        MinimapBackground_LoadGraphics((MinimapBackground *)p->obj);
    }
    list = gMinimap;
    for (i = 0; i < list->count; i++) {
        MinimapItem_Show((u8 *)list->items[i]);
    }
    MinimapItem_Show((u8 *)list->localItem);
    p->v8();
}

}

#pragma thumb reset

struct UnkStruct_0200cfc4 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    u8 pad[0x2c];
    void *f30;
};

#pragma thumb on
extern "C" void HudMinimap_Exit(UnkStruct_0200cfc4 *p)
{
    p->v24();
    if (p->f30 != NULL)
        ((void (*)(void *))MinimapBackground_UnloadGraphics)(p->f30);
}

void HudMinimap_unk_0200cfdc(void) {
}

void HudMinimap_unk_0200cfe0(void) {
}

void HudMinimap_Show(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x30);
    if (t0 != 0) {
        ((s32 (*)(...))MinimapBackground_Show)(t0);
    }
}

void HudMinimap_Hide(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x30);
    if (t0 != 0) {
        MinimapBackground_Hide((MinimapBackground *)t0);
    }
}

#pragma thumb reset

#define FX(v) ((s32)((v) > 0 ? (float)((v) << 12) + 0.5f : (float)((v) << 12) - 0.5f))
#pragma thumb on

static inline fx32 Rot(fx32 x, fx32 z, fx32 m, fx32 n)
{
    return FX_Mul(x, m) + FX_Mul(z, n);
}

void HudMinimap_Update(UnkStruct_0200d004 *self)
{
    s32 n; s32 i; Racer *r;
    if (self->f4c == 0) {
        n = (*(UnkG_0200d004 * *)&gGameData)->fb0c;
        for (i = 0; i < n; i++) {
            r = gRacers[i];
            if (r->animator->allStarState != 0) {
                self->f4c = r;
                MinimapItem_SetOwner(&self->f38, (s32)r);
                self->f38 = 1;
                self->f48->f20 = (u16)(self->f48->f20 + 0x200);
                break;
            }
        }
    } else if (self->f4c->animator->allStarState == 0) {
        self->f4c = 0;
        self->f38 = 0;
    } else {
        self->f48->f20 = (u16)(self->f48->f20 + 0x200);
    }

    if (gMinimap != 0 && (self->f2c = gMinimap->localItem) != 0) {
        UnkPos_0200d004 *p = (UnkPos_0200d004 *)self->f2c->owner;
        u16 idx = (u16)(((u64)(s64)self->f18 * 0xb60b60b60bULL + 0x80000000000ULL) >> 44);
        int s = FX_SinCosTable_[(idx >> 4) * 2];
        int c = FX_SinCosTable_[(idx >> 4) * 2 + 1];
        fx32 rx, ry;
        s16 x, y;
        rx = Rot(p->f4, p->fc, c, s);
        ry = Rot(p->f4, p->fc, -s, c);
        x = (s16)((((fx32 (*)(fx32, fx32))FX_Div)(rx, self->f8) >> 12) - self->f10);
        y = (s16)(self->f14 + (((fx32 (*)(fx32, fx32))FX_Div)(ry, self->fc) >> 12));
        if (self->f30 != 0) {
            if (self->f7) {
                MinimapBackground_SetScroll(self->f30, 0x37, -0x2c);
            } else {
#ifdef PLATFORM_DC
                dc_minimap_fit();
#else
                MinimapBackground_SetScroll(self->f30, (s16)(x + 2), (s16)(y - 0x38));
#endif
            }
        }
    }

    if (self->f2c != 0) {
        UnkPos_0200d004 *p = (UnkPos_0200d004 *)self->f2c->owner;
        u16 idx = (u16)(((u64)(s64)self->f18 * 0xb60b60b60bULL + 0x80000000000ULL) >> 44);
        int s = FX_SinCosTable_[(idx >> 4) * 2];
        int c = FX_SinCosTable_[(idx >> 4) * 2 + 1];
        fx32 rx, ry;
        s32 x, y;
        fx32 scale;
        rx = Rot(p->f4, p->fc, c, s);
        ry = Rot(p->f4, p->fc, -s, c);
        x = ((fx32 (*)(fx32, fx32))FX_Div)(rx, self->f8) - FX(self->f10) + 0x2000;
        y = ((fx32 (*)(fx32, fx32))FX_Div)(ry, self->fc) - -FX(self->f14) - 0x38000;
        scale = ((fx32 (*)(fx32, fx32))FX_Div)(0x1000, self->f30->scale);
        if (gMinimap != 0) {
            Minimap_PlaceIcons((Self_0200c870 *)gMinimap, scale, x, y, self->f7);
        }
    }
}

void HudMinimap_Draw(void) {
    s32 t0 = *(u32 *)((u8 *)&gMinimap);
    if (t0 != 0) {
        if (t0 != 0) {
            Minimap_Draw((Minimap *)t0);
        }
    }
}

#pragma thumb reset

