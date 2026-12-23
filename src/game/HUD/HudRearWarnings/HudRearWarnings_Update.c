// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_02009c78 {
    fx32 x, y, z;
    Vec_02009c78() {}
    Vec_02009c78(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_02009c78(const Vec_02009c78 &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02009c78 operator-(const Vec_02009c78 &o) const
    {
        return Vec_02009c78(x - o.x, y - o.y, z - o.z);
    }
};
typedef struct { fx32 m[9]; } Mtx33_02009c78;

typedef struct {
    u8 pad0[4];
    Vec_02009c78 pos;      /* 0x04 */
    u8 pad10[0x69c - 0x10];
    s32 f69c;
    u8 pad6a0[0x975 - 0x6a0];
    u8 f975;
} Racer_02009c78;

typedef struct {
    u8 pad0[4];
    Vec_02009c78 pos;      /* 0x04 */
    u8 pad10[0x50 - 0x10];
    Racer_02009c78 *f50;
    Racer_02009c78 *f54;
    u8 pad58[0x90 - 0x58];
    s32 f90;
    u8 pad94[0xa0 - 0x94];
    s32 fa0;
} Obj_02009c78;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
} Sub_02009c78;

typedef struct {
    u8 pad0[0x48];
    Sub_02009c78 *f48;
    u8 pad4c[0x774 - 0x4c];
    s32 f774;
} G_02009c78;

typedef struct {
    s32 a;
    s32 b;
} Ent_02009c78;

typedef struct {
    u8 pad0[7];
    u8 n1;
    Ent_02009c78 e1[5];    /* 0x08 */
    u8 n2;                 /* 0x30 */
    u8 pad31[3];
    Ent_02009c78 e2[4];    /* 0x34 */
} UnkStruct_02009c78;

typedef struct {
    u8 pad0[0xb];
    u8 fb;
    s32 fc;
    s32 f10;
} Snd_02009c78;

extern "C" {
extern Mtx33_02009c78 gCameraBasis;
extern u8 *gRenderList;
extern G_02009c78 *gRace;
extern Racer_02009c78 *gRacers[];
extern void *data_027e0068;
extern const u32 kRacerWarningIcons[];
extern const u32 kProjectileWarningIcons[];
extern u8 gUiSceneManager[];

fx32 VEC_DotProduct(const Vec_02009c78 *a, const Vec_02009c78 *b);
fx32 FX_Div(fx32 a, fx32 b);
fx32 FX_Mul(fx32 a, fx32 b);
Obj_02009c78 *ProjectilePool_GetActive(void *p, u8 i);
void UiSceneManager_SetAnimProgress(void *snd, u32 id, u32 a, u32 b, float f);
void UiSceneManager_SetAnimOverrides(void *snd, u32 id, u32 v);
Snd_02009c78 *UiSceneManager_EditTransform(void *snd, u32 id);
void HudRearWarnings_Update(UnkStruct_02009c78 *o, Racer_02009c78 *self);
}

#pragma thumb on
void HudRearWarnings_Update(UnkStruct_02009c78 *o, Racer_02009c78 *self)
{
    Mtx33_02009c78 m;
    Vec_02009c78 fwd;
    Vec_02009c78 right;
    u8 n1;
    u8 n2;
    fx32 t3;
    fx32 t5;
    fx32 px;
    fx32 py;
    fx32 pz;
    fx32 v1;
    fx32 v2;
    u8 i;
    fx32 dot, side;
    Obj_02009c78 *obj;
    Snd_02009c78 *s;
    u32 id;

    m = gCameraBasis;
    fwd = *(Vec_02009c78 *)&m.m[6];
    right = *(Vec_02009c78 *)&m.m[0];
    px = ((Vec_02009c78 *)(gRenderList + 0x2038))->x;
    py = ((Vec_02009c78 *)(gRenderList + 0x2038))->y;
    pz = ((Vec_02009c78 *)(gRenderList + 0x2038))->z;
    n1 = 0;
    n2 = 0;
    if (gRace->f48->f20 == 0) {
        for (i = n1; i < gRace->f774; i++) {
            Racer_02009c78 *r = gRacers[i];
            if (self->f69c != r->f69c && r->f975 == 0) {
                Vec_02009c78 d1(r->pos.x - px, r->pos.y - py, r->pos.z - pz);
                dot = VEC_DotProduct(&fwd, &d1);
                if (dot > -0x1f4000 && dot < 0x32000) {
                    side = VEC_DotProduct(&right, &d1);
                    if (side <= 0x96000 && side >= -0x96000) {
                        v1 = FX_Mul(FX_Div(side, -0x96000) + 0x1000, 0x800);
                        if (dot >= 0) {
                            dot = 0;
                        }
                        o->e1[n1].a = FX_Div(dot, -0x1f4000);
                        o->e1[n1].b = v1;
                        n1++;
                    }
                }
            }
        }
        for (i = 0; i < 12; i++) {
            obj = ProjectilePool_GetActive(data_027e0068, i);
            if (obj != NULL && obj->f50 != self
                && (obj->f90 == 3 || (obj->f90 == 4 && obj->f54 == self) || obj->fa0 == 9 || obj->f90 == 2)) {
                Vec_02009c78 d2(obj->pos.x - px, obj->pos.y - py, obj->pos.z - pz);
                dot = VEC_DotProduct(&fwd, &d2);
                if (dot > -0x3e8000 && dot < 0x32000) {
                    side = VEC_DotProduct(&right, &d2);
                    if (side > 0x96000) {
                        side = 0x96000;
                    }
                    if (side < -0x96000) {
                        side = -0x96000;
                    }
                    v2 = FX_Mul(FX_Div(side, -0x96000) + 0x1000, 0x800);
                    if (dot >= 0) {
                        dot = 0;
                    }
                    o->e2[n2].a = FX_Div(dot, -0x3e8000);
                    o->e2[n2].b = v2;
                    n2++;
                    if (n2 == 4) {
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < n1; i++) {
        t3 = o->e1[i].b;
        id = kRacerWarningIcons[i];
        UiSceneManager_SetAnimProgress(gUiSceneManager, id, 0xaba3004d, 0x41fbcf4f, (float)(0x1000 - o->e1[i].a) / 4096.0f);
        UiSceneManager_SetAnimOverrides(gUiSceneManager, id, 0x82);
        s = UiSceneManager_EditTransform(gUiSceneManager, id);
        if (s != NULL) {
            s->fc = t3;
            s->f10 = 0xea4;
            s->fb = FX_Mul(0xff000, 0x1000 - o->e1[i].a) >> 12;
        }
    }
    if (n1 < o->n1) {
        for (i = n1; i < o->n1; i++) {
            UiSceneManager_SetAnimProgress(gUiSceneManager, kRacerWarningIcons[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
        }
    }
    o->n1 = n1;
    for (i = 0; i < n2; i++) {
        t5 = o->e2[i].b;
        id = kProjectileWarningIcons[i];
        UiSceneManager_SetAnimProgress(gUiSceneManager, id, 0xaba3004d, 0x41fbcf4f, (float)(0x1000 - o->e2[i].a) / 4096.0f);
        UiSceneManager_SetAnimOverrides(gUiSceneManager, id, 0x82);
        s = UiSceneManager_EditTransform(gUiSceneManager, id);
        if (s != NULL) {
            s->fc = t5;
            s->f10 = 0xdaa;
            if (o->e1[i].a > 0x800) {
                s->fb = (u8)FX_Mul(0xff000, 0x1000 - o->e2[i].a) << 1;
            } else {
                s->fb = 0xff;
            }
        }
    }
    if (n2 < o->n2) {
        for (i = n2; i < o->n2; i++) {
            UiSceneManager_SetAnimProgress(gUiSceneManager, kProjectileWarningIcons[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
        }
    }
    o->n2 = n2;
}
#pragma thumb reset
