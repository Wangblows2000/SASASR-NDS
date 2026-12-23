// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
} UnkRect_02066f94;

typedef struct {
    u32 f0;
    UnkRect_02066f94 *f4;
    u32 f8;
    s32 fc;
    s32 f10;
} UnkInfo_02066f94;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
} UnkXform_02066f94;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} UnkVec_02066f94;

struct UnkObj_02066f94 {
    W20_VTABLE
    u8 pad4[0x30 - 4];
    UnkXform_02066f94 f30;
    u8 pad4c[0x4e - 0x30 - sizeof(UnkXform_02066f94)];
    u16 f4e;
    u8 pad50[0xcc - 0x50];
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 7;
    u8 padcf;
    u8 padd0[8];
    UnkObj_02066f94 *fd8;
    u8 paddc[0x11c - 0xdc];
    UnkVec_02066f94 v[4];
};

extern "C" void UiRenderer_BuildMatrix(s32 *m, UnkXform_02066f94 *x, s32 w, s32 h);
extern "C" void Mtx43_Concat(s32 *a, s32 *b, u8 *c);
extern "C" void Mtx43_TransformVec4(UnkVec_02066f94 *a, s32 *m, UnkVec_02066f94 *b);

#pragma thumb on
#pragma always_inline on
static inline s32 FxMul_02066f94(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline s32 ToFx_02066f94(s32 v) {
    return (s32)(v > 0 ? 0.5f + (float)(v << 12) : (float)(v << 12) - 0.5f);
}

struct UnkPoint_02066f94 {
    s32 x;
    s32 y;
};

struct UnkRectRef_02066f94 {
    UnkRect_02066f94 *p;
};

extern "C" BOOL UiPointer_ContainsPoint(UnkObj_02066f94 *o, s32 px, s32 py) {
    u32 i;
    UnkObj_02066f94 *parent;
    s32 w;
    s32 fy;
    UnkXform_02066f94 *x;
    s32 x0;
    s32 h;
    s32 fx;
    UnkPoint_02066f94 min;
    UnkPoint_02066f94 max;
    UnkRectRef_02066f94 r;

    /* dead stores and the struct locals fix the spill-slot order */
    max.x = 0;
    max.y = 0;
    parent = o->fd8;
    if (parent != 0 && !parent->b0) {
        return FALSE;
    }
    if (o->b0 && o->fcc != 0) {
        s32 x1;
        UnkInfo_02066f94 *info;
        s32 y0;
        s32 y1;
        s32 m[12];
        if (parent != 0) {
            if (parent->f4e == 0) {
                return FALSE;
            }
        } else if (o->f4e == 0) {
            return FALSE;
        }
        x = &o->f30;
        info = (UnkInfo_02066f94 *)o->v31();
        r.p = info->f4;
        w = FxMul_02066f94(info->fc << 8, x->f14);
        h = FxMul_02066f94(info->f10 * 0xc0, x->f18);
        x0 = -w;
        x1 = FxMul_02066f94(r.p->fc << 8, x->f14) - w;
        y0 = -h;
        y1 = FxMul_02066f94(r.p->f10 * 0xc0, x->f18) - h;
        o->v[0].x = x0;
        o->v[0].y = y0;
        o->v[0].z = 0x1000;
        o->v[0].w = 0x1000;
        o->v[1].x = x1;
        o->v[1].y = y0;
        o->v[1].z = 0x1000;
        o->v[1].w = 0x1000;
        o->v[2].x = x1;
        o->v[2].y = y1;
        o->v[2].z = 0x1000;
        o->v[2].w = 0x1000;
        o->v[3].x = x0;
        o->v[3].y = y1;
        o->v[3].z = 0x1000;
        o->v[3].w = 0x1000;
        UiRenderer_BuildMatrix(m, x, info->fc, info->f10);
        if (parent != 0) {
            Mtx43_Concat(m, m, (u8 *)parent + 0x124);
        }
        for (i = 0; i < 4; i++) {
            Mtx43_TransformVec4(&o->v[i], m, &o->v[i]);
        }
    }
    o->v31();
    fx = ToFx_02066f94(px);
    fy = ToFx_02066f94(py);
    min.x = 0x4e20000;
    max.x = -0x4e20000;
    min.y = 0x4e20000;
    max.y = -0x4e20000;
    if (o->v[0].x < min.x) min.x = o->v[0].x;
    if (min.x > o->v[1].x) min.x = o->v[1].x;
    if (min.x > o->v[2].x) min.x = o->v[2].x;
    if (min.x > o->v[3].x) min.x = o->v[3].x;
    if (o->v[0].x > max.x) max.x = o->v[0].x;
    if (max.x < o->v[1].x) max.x = o->v[1].x;
    if (max.x < o->v[2].x) max.x = o->v[2].x;
    if (max.x < o->v[3].x) max.x = o->v[3].x;
    if (o->v[0].y < min.y) min.y = o->v[0].y;
    if (min.y > o->v[1].y) min.y = o->v[1].y;
    if (min.y > o->v[2].y) min.y = o->v[2].y;
    if (min.y > o->v[3].y) min.y = o->v[3].y;
    if (o->v[0].y > max.y) max.y = o->v[0].y;
    if (max.y < o->v[1].y) max.y = o->v[1].y;
    if (max.y < o->v[2].y) max.y = o->v[2].y;
    if (max.y < o->v[3].y) max.y = o->v[3].y;
    if (fx > min.x && fx < max.x && fy > min.y && fy < max.y) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
