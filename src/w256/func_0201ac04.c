#include <nitro/types.h>

#pragma thumb on

typedef struct { fx32 x, y, z; } UnkVec_0201ac04;

typedef struct {
    u8 pad0[0x18];
    UnkVec_0201ac04 dir;
} UnkSub_0201ac04;

typedef struct {
    u8 pad0[4];
    UnkVec_0201ac04 pos;
    UnkSub_0201ac04 sub;
} UnkEnt_0201ac04;

typedef struct {
    u8 pad0[4];
    UnkEnt_0201ac04 *f4;
    u8 pad8[0x94 - 8];
    s32 f94;
} UnkStruct_0201ac04;

typedef struct {
    u8 pad0[0xc];
    s32 fc;
} UnkG74_0201ac04;

extern UnkEnt_0201ac04 *data_027e0074[];
extern UnkG74_0201ac04 data_021048f4;
extern u8 *data_027e006c;

void func_020cdbe8(UnkVec_0201ac04 *src, UnkVec_0201ac04 *dst);
fx32 func_020cdacc(UnkVec_0201ac04 *a, UnkVec_0201ac04 *b);

static inline void Set_0201ac04(UnkVec_0201ac04 *d, fx32 x, fx32 y, fx32 z) {
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline s32 Abs_0201ac04(s32 x) {
    if (x < 0) {
        x = -x;
    }
    return x;
}

#define MAX_0201ac04(a, b) ((a) >= (b) ? (a) : (b))

static inline s32 Dist_0201ac04(const s32 *a, const s32 *b) {
    s32 dx = Abs_0201ac04(a[0] - b[0]);
    s32 dy = Abs_0201ac04(a[1] - b[1]);
    s32 dz = Abs_0201ac04(a[2] - b[2]);
    return MAX_0201ac04(dx, MAX_0201ac04(dy, dz));
}

static inline void Sub_0201ac04(const UnkVec_0201ac04 *a, const UnkVec_0201ac04 *b, UnkVec_0201ac04 *d) {
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Copy_0201ac04(const UnkVec_0201ac04 *a, UnkVec_0201ac04 *d) {
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static inline void GetDir_0201ac04(const UnkSub_0201ac04 *a, UnkVec_0201ac04 *d) {
    const UnkVec_0201ac04 *s = &a->dir;
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Neg_0201ac04(const UnkVec_0201ac04 *a, s32 *d) {
    Set_0201ac04((UnkVec_0201ac04 *)d, -a->x, -a->y, -a->z);
}

BOOL func_0201ac04(UnkStruct_0201ac04 *p, s32 *dist, s32 *thr) {
    UnkVec_0201ac04 v;
    UnkVec_0201ac04 w;
    BOOL found = FALSE;
    s32 i;
    UnkEnt_0201ac04 *e;
    UnkEnt_0201ac04 *s;

    for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
        e = data_027e0074[i];
        s = p->f4;
        if (e == s) {
            continue;
        }
        if (*dist <= Dist_0201ac04((s32 *)&e->pos, (s32 *)&s->pos)) {
            continue;
        }
        if (data_021048f4.fc == *thr) {
            found = TRUE;
            break;
        }
        Set_0201ac04(&v, e->pos.x - s->pos.x, e->pos.y - s->pos.y, e->pos.z - s->pos.z);
        if (v.x == 0 && v.y == 0 && v.z == 0) {
            continue;
        }
        func_020cdbe8(&v, &v);
        {
            UnkSub_0201ac04 *sb = &p->f4->sub;
            GetDir_0201ac04(sb, &w);
        }
        if (p->f94 != 0) {
            UnkVec_0201ac04 t;
            Neg_0201ac04(&w, (s32 *)&t);
            Copy_0201ac04(&t, &w);
        }
        if (*thr < func_020cdacc(&w, &v)) {
            found = TRUE;
            break;
        }
    }
    return found;
}

#pragma thumb reset
