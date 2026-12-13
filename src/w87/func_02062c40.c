// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 f0;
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
} UnkKey_02062c40;

typedef struct {
    u8 pad0[4];
    UnkKey_02062c40 *keys;
    u16 count;
} UnkTrack_02062c40;

extern "C" u8 func_02062b50(u8 a, u8 b, s32 f);
extern "C" void func_02062b3c(void);
extern "C" s64 func_020cdf58(s32 x);

#pragma thumb on
#pragma always_inline on

static inline s32 FxMul_02062c40(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline s32 Lerp_02062c40(s32 a, s32 b, s32 f) {
    return a + ((b - a) * f >> 12);
}

extern "C" void func_02062c40(UnkTrack_02062c40 *t, UnkKey_02062c40 *out, u32 time, s32 mode, u8 flags) {
    u32 kt;
    u32 last;
    u32 lo;
    u32 idx;
    u32 hi;
    UnkKey_02062c40 *k;
    UnkKey_02062c40 *next;
    s32 f;
    if (t->count == 1) {
        k = t->keys;
        out->f0 = k->f0;
        out->t = k->t;
        out->f1e = k->f1e;
        if (!(flags & 2)) {
            out->fc = k->fc;
            out->f10 = k->f10;
        }
        if (!(flags & 8)) {
            out->f14 = k->f14;
            out->f18 = k->f18;
        }
        if (!(flags & 0x10)) {
            out->c8 = k->c8;
        }
        if (!(flags & 0x20)) {
            out->c9 = k->c9;
        }
        if (!(flags & 0x40)) {
            out->ca = k->ca;
        }
        if (!(flags & 0x80)) {
            out->cb = k->cb;
        }
        if (!(flags & 4)) {
            out->f20 = k->f20;
        }
        out->f24 = k->f24;
        return;
    }
    last = t->count - 1;
    hi = last;
    lo = 0;
    if (hi > 10) {
        while (lo <= hi) {
            idx = (lo + hi) >> 1;
            k = &t->keys[idx];
            kt = k->t;
            if (time > kt && time > k[1].t) {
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
            if (idx + 1 <= hi && k[1].t >= time) {
                break;
            }
        }
    }
    if (time <= k->t || idx >= last) {
        out->t = k->t;
        if (!(flags & 2)) {
            out->fc = k->fc;
            out->f10 = k->f10;
        }
        if (!(flags & 8)) {
            out->f14 = k->f14;
            out->f18 = k->f18;
        }
        if (!(flags & 0x10)) {
            out->c8 = k->c8;
        }
        if (!(flags & 0x20)) {
            out->c9 = k->c9;
        }
        if (!(flags & 0x40)) {
            out->ca = k->ca;
        }
        if (!(flags & 0x80)) {
            out->cb = k->cb;
        }
        if (!(flags & 4)) {
            out->f20 = k->f20;
        }
        out->f1e = k->f1e;
        out->f24 = k->f24;
        return;
    }
    next = k + 1;
    f = ((time - k->t) << 12) / (next->t - k->t);
    if (mode == 1) {
        f = 0x1000 - ((s32)(func_020cdf58(FxMul_02062c40(f, 0x3244)) >> 20) + 0x1000) / 2;
    }
    out->t = Lerp_02062c40(k->t, next->t, f);
    if (!(flags & 0x10)) {
        out->c8 = func_02062b50(k->c8, next->c8, f);
    }
    if (!(flags & 0x20)) {
        out->c9 = func_02062b50(k->c9, next->c9, f);
    }
    if (!(flags & 0x40)) {
        out->ca = func_02062b50(k->ca, next->ca, f);
    }
    if (!(flags & 0x80)) {
        out->cb = func_02062b50(k->cb, next->cb, f);
    }
    if (!(flags & 2)) {
        out->fc = Lerp_02062c40(k->fc, next->fc, f);
        out->f10 = Lerp_02062c40(k->f10, next->f10, f);
    }
    if (!(flags & 8)) {
        out->f14 = Lerp_02062c40(k->f14, next->f14, f);
        out->f18 = Lerp_02062c40(k->f18, next->f18, f);
    }
    if (!(flags & 4)) {
        out->f20 = Lerp_02062c40(k->f20, next->f20, f);
    }
    out->f24 = Lerp_02062c40(k->f24, next->f24, f);
    if (k->f24 != next->f24) {
        func_02062b3c();
    }
    out->f1e = k->f1e;
    if (time == next->t) {
        out->f1e = next->f1e;
    }
}
#pragma thumb reset
