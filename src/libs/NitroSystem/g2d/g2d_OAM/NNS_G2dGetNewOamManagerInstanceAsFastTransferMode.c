#include <nitro/types.h>

#pragma thumb on

/* OAM manager: owner id of every OAM entry / affine entry, one table per screen. */
typedef struct {
    u16 a[0x80];
    u16 map[0x200];
    u16 b[0x20];
} UnkTab_020c16a4;

typedef struct {
    u16 from;
    u16 to;
    u16 cur;
} Region_020c16a4;

typedef struct {
    s32 screen;          /* 0x00 */
    Region_020c16a4 oam; /* 0x04 */
    Region_020c16a4 aff; /* 0x0a */
    u16 id;              /* 0x10 */
    u16 pad;
    BOOL used;           /* 0x14 */
} UnkObj_020c16a4;

extern UnkTab_020c16a4 oamCache_[];
extern u16 numRegisterdInstance_;
void MIi_CpuClear16(u16 val, void *dst, u32 size);

static inline BOOL IsFree(u16 *tab, u16 s, u16 e) {
    u16 *p;
    u16 *q;
    p = (u16 *)((u8 *)tab + s * 2);
    q = (u16 *)((u8 *)tab + e * 2);
    for (; p <= q;) {
        if (*p != 0xffff) {
            return FALSE;
        }
        p++;
    }
    return TRUE;
}

/* The cast differs from IsFree's on purpose: only the scaled index is shared. */
static inline void Occupy(u16 *tab, u16 s, u16 e, u16 id) {
    MIi_CpuClear16(id, (u16 *)((u32)tab + s * 2), (e - s + 1) * 2);
}

static inline void SetRegion(Region_020c16a4 *r, u16 from, u16 to) {
    r->from = from;
    r->to = to;
    r->cur = from;
}

static inline u16 NewId(void) {
    return numRegisterdInstance_++;
}

BOOL NNS_G2dGetNewOamManagerInstanceAsFastTransferMode(UnkObj_020c16a4 *o, u16 start, u16 n, s32 screen) {
    UnkTab_020c16a4 *t = &oamCache_[screen];
    u16 end = start + (n - 1);
    if (IsFree(t->a, start, end)) {
        o->id = NewId();
        SetRegion(&o->oam, start, end);
        Occupy(t->a, start, end, o->id);
    } else {
        return FALSE;
    }
    {
        u16 s2 = start >> 2;
        u16 e2 = s2 + ((u16)(n >> 2) - 1);
        u16 *tb = oamCache_[screen].b;
        if (IsFree(tb, s2, e2)) {
            SetRegion(&o->aff, s2, e2);
            Occupy(tb, s2, e2, o->id);
        } else {
            return FALSE;
        }
    }
    o->used = TRUE;
    o->screen = screen;
    return TRUE;
}

#pragma thumb reset
