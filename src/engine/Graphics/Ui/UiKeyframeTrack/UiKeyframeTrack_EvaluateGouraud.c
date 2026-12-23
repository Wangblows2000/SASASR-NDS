// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u8 pad0[4];
    u32 t;
    u8 c8;
    u8 c9;
    u8 ca;
    u8 cb;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1c[2];
    u16 f1e;
    s32 f20;
    s32 f24;
} UnkBase_020628c0;

typedef struct {
    u8 b[16];
} UnkCol_020628c0;

typedef struct {
    UnkBase_020628c0 base;
    UnkCol_020628c0 col;
} UnkKey_020628c0;

typedef struct {
    u8 pad0[4];
    UnkKey_020628c0 *keys;
    u16 count;
} UnkTrack_020628c0;

extern "C" void UiKeyframe_Copy(UnkBase_020628c0 *d, const UnkKey_020628c0 *s);
extern "C" u8 LerpU8(u8 a, u8 b, s32 f);
extern "C" void UiDrawLayer_RequestFullSort(void);
extern "C" s64 FX_CosFx64c(s32 x);

#pragma thumb on
#pragma always_inline on

static inline s32 FxMul_020628c0(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline s32 Lerp_020628c0(s32 a, s32 b, s32 f) {
    return a + ((b - a) * f >> 12);
}

static inline void CopyKey_020628c0(UnkKey_020628c0 *d, const UnkKey_020628c0 *s) {
    UiKeyframe_Copy(&d->base, s);
    d->col = s->col;
}

extern "C" void UiKeyframeTrack_EvaluateGouraud(UnkTrack_020628c0 *t, UnkBase_020628c0 *outA, UnkKey_020628c0 *outB, u32 time, s32 mode, u8 flags) {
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
        UiKeyframe_Copy(outA, t->keys);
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
            kt = k->base.t;
            if (time > kt && time > k[1].base.t) {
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
            if (idx + 1 <= last && k[1].base.t >= time) {
                break;
            }
        }
    }
    if (time <= k->base.t || idx >= last) {
        UiKeyframe_Copy(outA, k);
        CopyKey_020628c0(outB, k);
        return;
    }
    next = k + 1;
    f = ((time - k->base.t) << 12) / (next->base.t - k->base.t);
    if (mode == 1) {
        f = 0x1000 - ((s32)(FX_CosFx64c(FxMul_020628c0(f, 0x3244)) >> 20) + 0x1000) / 2;
    }
    outA->t = Lerp_020628c0(k->base.t, next->base.t, f);
    outA->f24 = Lerp_020628c0(k->base.f24, next->base.f24, f);
    if (k->base.f24 != next->base.f24) {
        UiDrawLayer_RequestFullSort();
    }
    if (!(flags & 2)) {
        outA->fc = Lerp_020628c0(k->base.fc, next->base.fc, f);
        outA->f10 = Lerp_020628c0(k->base.f10, next->base.f10, f);
    }
    if (!(flags & 8)) {
        outA->f14 = Lerp_020628c0(k->base.f14, next->base.f14, f);
        outA->f18 = Lerp_020628c0(k->base.f18, next->base.f18, f);
    }
    if (!(flags & 0x10)) {
        outA->c8 = LerpU8(k->base.c8, next->base.c8, f);
    }
    if (!(flags & 0x20)) {
        outA->c9 = LerpU8(k->base.c9, next->base.c9, f);
    }
    if (!(flags & 0x40)) {
        outA->ca = LerpU8(k->base.ca, next->base.ca, f);
    }
    if (!(flags & 0x80)) {
        outA->cb = LerpU8(k->base.cb, next->base.cb, f);
    }
    if (!(flags & 4)) {
        outA->f20 = Lerp_020628c0(k->base.f20, next->base.f20, f);
    }
    outA->f1e = k->base.f1e;
    if (time == next->base.t) {
        outA->f1e = next->base.f1e;
    }
    outB->base.c8 = outA->c8;
    outB->base.c9 = outA->c9;
    outB->base.ca = outA->ca;
    outB->base.cb = outA->cb;
    outB->base.fc = outA->fc;
    outB->base.f10 = outA->f10;
    outB->base.f14 = outA->f14;
    outB->base.f18 = outA->f18;
    outB->base.f20 = outA->f20;
    outB->base.f24 = outA->f24;
    outB->base.f1e = outA->f1e;
    for (j = 0; j < 16; j++) {
        outB->col.b[j] = LerpU8(k->col.b[j], next->col.b[j], f);
    }
}
#pragma thumb reset
