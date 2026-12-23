// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiDrawLayer.h"
#include "engine/Graphics/Ui/UiGroup.h"
#include "libs/NitroSDK/fx/fx_sincos.h"

#pragma thumb on

s32 UiKeyframeTrack_GetKeyframe(u8 *p0, s32 p1) {
    return (*(u32 *)((u8 *)p0 + 0x4) + ((s32)p1 * 0x28));
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on
UiKeyframe *UiKeyframeTrack_FindKeyframe(const UnkStruct_func_020627c8 *t, u32 key) {
    u32 i;
    for (i = 0; i < t->count; i++) {
        if (key == t->ent[i].key) {
            return &t->ent[i];
        }
    }
    return (UiKeyframe *)NULL;
}

UnkStruct_func_020627ec_Ent *UiKeyframeTrack_FindParticleKeyframe(const UnkStruct_func_020627ec *t, u32 key) {
    u32 i;
    for (i = 0; i < t->count; i++) {
        if (key == t->ent[i].key) {
            return &t->ent[i];
        }
    }
    return (UnkStruct_func_020627ec_Ent *)NULL;
}

UnkStruct_func_02062810_Ent *UiKeyframeTrack_FindGouraudKeyframe(const UnkStruct_func_02062810 *t, u32 key) {
    u32 i;
    for (i = 0; i < t->count; i++) {
        if (key == t->ent[i].key) {
            return &t->ent[i];
        }
    }
    return (UnkStruct_func_02062810_Ent *)NULL;
}

UnkStruct_func_02062834_Ent *UiKeyframeTrack_FindParticleKeyframeByFrame(const UnkStruct_func_02062834 *t, u32 key) {
    u32 lo;
    u32 hi;
    lo = 0;
    hi = t->count;
    while (lo <= hi) {
        u32 mid = (lo + hi) >> 1;
        if (key > t->ent[mid].key) {
            lo = mid + 1;
        } else if (key < t->ent[mid].key) {
            hi = mid - 1;
        } else {
            return &t->ent[mid];
        }
    }
    return (UnkStruct_func_02062834_Ent *)NULL;
}

UnkStruct_func_02062868_Ent *UiKeyframeTrack_FindGouraudKeyframeByFrame(const UnkStruct_func_02062868 *t, u32 key) {
    u32 lo;
    u32 hi;
    lo = 0;
    hi = t->count;
    while (lo <= hi) {
        u32 mid = (lo + hi) >> 1;
        if (key > t->ent[mid].key) {
            lo = mid + 1;
        } else if (key < t->ent[mid].key) {
            hi = mid - 1;
        } else {
            return &t->ent[mid];
        }
    }
    return (UnkStruct_func_02062868_Ent *)NULL;
}

UiKeyframe *UiKeyframeTrack_FindKeyframeForEdit(UnkStruct_func_0206289c *t, u32 key) {
    u32 i;
    for (i = 0; i < t->count; i++) {
        if (key == t->ent[i].key) {
            return &t->ent[i];
        }
    }
    return (UiKeyframe *)NULL;
}

#pragma always_inline on

static inline s32 FxMul_020628c0(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline s32 Lerp_020628c0(s32 a, s32 b, s32 f) {
    return a + ((b - a) * f >> 12);
}

static inline void CopyKey_020628c0(UnkKey_020628c0 *d, const UnkKey_020628c0 *s) {
    UiKeyframe_Copy(&d->base, (const UiKeyframe *)s);
    d->col = s->col;
}

extern "C" void UiKeyframeTrack_EvaluateGouraud(UnkTrack_020628c0 *t, UiKeyframe *outA, UnkKey_020628c0 *outB, u32 time, s32 mode, u8 flags) {
    u32 kt;
    s32 f;
    u32 hi;
    u32 last;
    u32 lo;
    u32 idx;
    UnkKey_020628c0 *k;
    UnkKey_020628c0 *next;
    u32 j;
    if (t->count == 1) {
        UiKeyframe_Copy(outA, (const UiKeyframe *)t->keys);
        CopyKey_020628c0(outB, t->keys);
        return;
    }
    last = t->count - 1;
    lo = 0;
    hi = last;
    if (last > 10) {
        while (lo <= hi) {
            idx = (lo + hi) >> 1;
            k = &t->keys[idx];
            kt = k->base.frame;
            if (time > kt && time > k[1].base.frame) {
                lo = idx + 1;
            } else if (time < kt) {
                hi = idx - 1;
            } else {
                break;
            }
        }
    } else {
        for (idx = lo; idx <= last; idx++) {
            k = &t->keys[idx];
            if (idx + 1 <= last && k[1].base.frame >= time) {
                break;
            }
        }
    }
    if (time <= k->base.frame || idx >= last) {
        UiKeyframe_Copy(outA, (const UiKeyframe *)k);
        CopyKey_020628c0(outB, k);
        return;
    }
    next = k + 1;
    f = ((time - k->base.frame) << 12) / (next->base.frame - k->base.frame);
    if (mode == 1) {
        f = 0x1000 - ((s32)(FX_CosFx64c(FxMul_020628c0(f, 0x3244)) >> 20) + 0x1000) / 2;
    }
    outA->frame = Lerp_020628c0(k->base.frame, next->base.frame, f);
    outA->depth = Lerp_020628c0(k->base.depth, next->base.depth, f);
    if (k->base.depth != next->base.depth) {
        UiDrawLayer_RequestFullSort();
    }
    if (!(flags & 2)) {
        outA->x = Lerp_020628c0(k->base.x, next->base.x, f);
        outA->y = Lerp_020628c0(k->base.y, next->base.y, f);
    }
    if (!(flags & 8)) {
        outA->scaleX = Lerp_020628c0(k->base.scaleX, next->base.scaleX, f);
        outA->scaleY = Lerp_020628c0(k->base.scaleY, next->base.scaleY, f);
    }
    if (!(flags & 0x10)) {
        outA->r = LerpU8(k->base.r, next->base.r, f);
    }
    if (!(flags & 0x20)) {
        outA->g = LerpU8(k->base.g, next->base.g, f);
    }
    if (!(flags & 0x40)) {
        outA->b = LerpU8(k->base.b, next->base.b, f);
    }
    if (!(flags & 0x80)) {
        outA->a = LerpU8(k->base.a, next->base.a, f);
    }
    if (!(flags & 4)) {
        outA->rotation = Lerp_020628c0(k->base.rotation, next->base.rotation, f);
    }
    outA->isShown = k->base.isShown;
    if (time == next->base.frame) {
        outA->isShown = next->base.isShown;
    }
    outB->base.r = outA->r;
    outB->base.g = outA->g;
    outB->base.b = outA->b;
    outB->base.a = outA->a;
    outB->base.x = outA->x;
    outB->base.y = outA->y;
    outB->base.scaleX = outA->scaleX;
    outB->base.scaleY = outA->scaleY;
    outB->base.rotation = outA->rotation;
    outB->base.depth = outA->depth;
    outB->base.isShown = outA->isShown;
    for (j = 0; j < 16; j++) {
        outB->col.b[j] = LerpU8(k->col.b[j], next->col.b[j], f);
    }
}
#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma thumb on

void UiDrawLayer_RequestFullSort(void) {
    u32 i;
    for (i = 0; i < 2; i++) {
        gUiNeedsFullSort[i] = 1;
    }
}

s32 LerpU8(s32 p0, s32 p1, s32 p2) {
    return ((u32)(((s32)p0 + ((s32)((s32)p2 * ((s32)p1 - (s32)p0)) >> 0xc)) << 0x18) >> 0x18);
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on
void UiKeyframeTrack_EvaluateParticle(UnkStruct_02062b60 *t, void *out, void *out2, u32 key) {
    u32 last;
    u32 lo;
    u32 i;
    u32 hi;
    UnkStruct_02062b60_Ent *e;
    if (t->count == 1) {
        UiKeyframe_Copy((UiKeyframe *)out, (const UiKeyframe *)t->ent);
        UiParticleKeyframe_Copy((u8 *)out2, (u8 *)t->ent);
        return;
    }
    lo = 0;
    last = t->count - 1;
    hi = last;
    if (hi > 10) {
        while (lo <= hi) {
            i = (lo + hi) >> 1;
            e = &t->ent[i];
            if (key > e->key && key > e[1].key) {
                lo = i + 1;
            } else if (key < e->key) {
                hi = i - 1;
            } else {
                break;
            }
        }
    } else {
        for (i = lo; i <= hi; i++) {
            e = &t->ent[i];
            if (i + 1 <= hi && e[1].key >= key) {
                break;
            }
        }
    }
    if (key > e->key && i < last) {
        return;
    }
    UiKeyframe_Copy((UiKeyframe *)out, (const UiKeyframe *)e);
    UiParticleKeyframe_Copy((u8 *)out2, (u8 *)e);
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiParticleKeyframe_Copy(u8 *p0, u8 *p1) {
    UiKeyframe_Copy((UiKeyframe *)p0, (const UiKeyframe *)p1);
    *(u32 *)((u8 *)p0 + 0x28) = *(u32 *)((u8 *)p1 + 0x28);
    *(u32 *)((u8 *)p0 + 0x2c) = *(u32 *)((u8 *)p1 + 0x2c);
    *(u32 *)((u8 *)p0 + 0x30) = *(u32 *)((u8 *)p1 + 0x30);
    *(u32 *)((u8 *)p0 + 0x34) = *(u32 *)((u8 *)p1 + 0x34);
    *(u32 *)((u8 *)p0 + 0x38) = *(u32 *)((u8 *)p1 + 0x38);
    *(u32 *)((u8 *)p0 + 0x3c) = *(u32 *)((u8 *)p1 + 0x3c);
    *(u32 *)((u8 *)p0 + 0x40) = *(u32 *)((u8 *)p1 + 0x40);
    *(u32 *)((u8 *)p0 + 0x44) = *(u32 *)((u8 *)p1 + 0x44);
    *(u32 *)((u8 *)p0 + 0x48) = *(u32 *)((u8 *)p1 + 0x48);
    *(u32 *)((u8 *)p0 + 0x4c) = *(u32 *)((u8 *)p1 + 0x4c);
    *(u32 *)((u8 *)p0 + 0x50) = *(u32 *)((u8 *)p1 + 0x50);
    *(u32 *)((u8 *)p0 + 0x54) = *(u32 *)((u8 *)p1 + 0x54);
    *(u32 *)((u8 *)p0 + 0x58) = *(u32 *)((u8 *)p1 + 0x58);
    *(u32 *)((u8 *)p0 + 0x5c) = *(u32 *)((u8 *)p1 + 0x5c);
    *(u32 *)((u8 *)p0 + 0x60) = *(u32 *)((u8 *)p1 + 0x60);
    return (s32)p0;
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on
#pragma always_inline on

static inline s32 FxMul_02062c40(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline s32 Lerp_02062c40(s32 a, s32 b, s32 f) {
    return a + ((b - a) * f >> 12);
}

extern "C" void UiKeyframeTrack_Evaluate(UnkTrack_02062c40 *t, UiKeyframe *out, u32 time, s32 mode, u8 flags) {
    u32 kt;
    u32 last;
    u32 lo;
    u32 idx;
    u32 hi;
    UiKeyframe *k;
    UiKeyframe *next;
    s32 f;
    if (t->count == 1) {
        k = t->keys;
        out->key = k->key;
        out->frame = k->frame;
        out->isShown = k->isShown;
        if (!(flags & 2)) {
            out->x = k->x;
            out->y = k->y;
        }
        if (!(flags & 8)) {
            out->scaleX = k->scaleX;
            out->scaleY = k->scaleY;
        }
        if (!(flags & 0x10)) {
            out->r = k->r;
        }
        if (!(flags & 0x20)) {
            out->g = k->g;
        }
        if (!(flags & 0x40)) {
            out->b = k->b;
        }
        if (!(flags & 0x80)) {
            out->a = k->a;
        }
        if (!(flags & 4)) {
            out->rotation = k->rotation;
        }
        out->depth = k->depth;
        return;
    }
    last = t->count - 1;
    hi = last;
    lo = 0;
    if (hi > 10) {
        while (lo <= hi) {
            idx = (lo + hi) >> 1;
            k = &t->keys[idx];
            kt = k->frame;
            if (time > kt && time > k[1].frame) {
                lo = idx + 1;
            } else if (time < kt) {
                hi = idx - 1;
            } else {
                break;
            }
        }
    } else {
        for (idx = lo; idx <= hi; idx++) {
            k = &t->keys[idx];
            if (idx + 1 <= hi && k[1].frame >= time) {
                break;
            }
        }
    }
    if (time <= k->frame || idx >= last) {
        out->frame = k->frame;
        if (!(flags & 2)) {
            out->x = k->x;
            out->y = k->y;
        }
        if (!(flags & 8)) {
            out->scaleX = k->scaleX;
            out->scaleY = k->scaleY;
        }
        if (!(flags & 0x10)) {
            out->r = k->r;
        }
        if (!(flags & 0x20)) {
            out->g = k->g;
        }
        if (!(flags & 0x40)) {
            out->b = k->b;
        }
        if (!(flags & 0x80)) {
            out->a = k->a;
        }
        if (!(flags & 4)) {
            out->rotation = k->rotation;
        }
        out->isShown = k->isShown;
        out->depth = k->depth;
        return;
    }
    next = k + 1;
    f = ((time - k->frame) << 12) / (next->frame - k->frame);
    if (mode == 1) {
        f = 0x1000 - ((s32)(FX_CosFx64c(FxMul_02062c40(f, 0x3244)) >> 20) + 0x1000) / 2;
    }
    out->frame = Lerp_02062c40(k->frame, next->frame, f);
    if (!(flags & 0x10)) {
        out->r = LerpU8(k->r, next->r, f);
    }
    if (!(flags & 0x20)) {
        out->g = LerpU8(k->g, next->g, f);
    }
    if (!(flags & 0x40)) {
        out->b = LerpU8(k->b, next->b, f);
    }
    if (!(flags & 0x80)) {
        out->a = LerpU8(k->a, next->a, f);
    }
    if (!(flags & 2)) {
        out->x = Lerp_02062c40(k->x, next->x, f);
        out->y = Lerp_02062c40(k->y, next->y, f);
    }
    if (!(flags & 8)) {
        out->scaleX = Lerp_02062c40(k->scaleX, next->scaleX, f);
        out->scaleY = Lerp_02062c40(k->scaleY, next->scaleY, f);
    }
    if (!(flags & 4)) {
        out->rotation = Lerp_02062c40(k->rotation, next->rotation, f);
    }
    out->depth = Lerp_02062c40(k->depth, next->depth, f);
    if (k->depth != next->depth) {
        UiDrawLayer_RequestFullSort();
    }
    out->isShown = k->isShown;
    if (time == next->frame) {
        out->isShown = next->isShown;
    }
}
#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

