#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMtx_020c2338 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
} UnkMtx_020c2338;

typedef struct UnkCb_020c2338 {
    u8 pad0[0x10];
    u32 enabled;                     /* 0x10 */
    u32 affine;                      /* 0x14 */
    u8 pad18[0x10];
    s32 x;                           /* 0x28 */
    s32 y;                           /* 0x2c */
    struct UnkCb_020c2338 *next;     /* 0x30 */
} UnkCb_020c2338;

typedef struct UnkRnd_020c2338 {
    u8 pad0[0x70];
    UnkCb_020c2338 *list;            /* 0x70 */
    UnkCb_020c2338 *cur;             /* 0x74 */
    u32 pad78;
    u32 flags;                       /* 0x7c */
} UnkRnd_020c2338;

typedef struct UnkState_020c2338 {
    u32 unk0;
    u32 flag;
    UnkRnd_020c2338 *rnd;
    u32 idx;
} UnkState_020c2338;

typedef struct UnkTmp_020c2338 {
    u16 id;
    u16 pad2;
    u32 pal;
    u8 pad8[0x10];
    s32 tx;
    s32 ty;
} UnkTmp_020c2338;

typedef struct UnkSlot_020c2338 {
    u16 slot;
    u16 key;
    u16 state;
    u16 pad6;
} UnkSlot_020c2338;

typedef struct UnkAff_020c2338 {
    s32 m[8];
} UnkAff_020c2338;

typedef struct UnkCache_020c2338 {
    u16 n;
    u16 pad2;
    UnkAff_020c2338 *tab[1];
} UnkCache_020c2338;

typedef struct UnkCfg_020c2338 {
    u32 unk0;
    u32 cache;
} UnkCfg_020c2338;

extern UnkState_020c2338 data_0212513c;
extern UnkTmp_020c2338 data_02113a38;
extern UnkCfg_020c2338 data_021260cc;
extern UnkCache_020c2338 data_02125ccc;
extern UnkAff_020c2338 data_021258cc[];
extern UnkSlot_020c2338 data_021251cc[];
extern UnkMtx_020c2338 data_021252cc[];
extern UnkMtx_020c2338 data_02113a40;
extern u32 data_0212514c[];

void func_020c1fa8(void);
void func_020c430c(const UnkMtx_020c2338 *m, UnkAff_020c2338 *a);
void func_020c42d4(const UnkMtx_020c2338 *m);
void func_020c431c(UnkRnd_020c2338 *r, u32 v);
void func_020c4320(UnkRnd_020c2338 *r, UnkCb_020c2338 *cb);
void func_020c42cc(UnkRnd_020c2338 *r, s32 x, s32 y);
void func_020c436c(UnkRnd_020c2338 *r);
void func_020c4414(void);
void func_020c44b8(const void *cell, s32 pal);
void func_020c444c(const void *cell);

static inline BOOL UseAffineCache(void) {
    if (data_0212513c.flag == 0 && data_02113a38.id != 0xfffe) {
        return TRUE;
    }
    return FALSE;
}

static inline UnkMtx_020c2338 *CurMtx(void) {
    if (data_0212513c.flag) {
        data_02113a38.tx = data_021252cc[data_0212513c.idx].tx;
        data_02113a38.ty = data_021252cc[data_0212513c.idx].ty;
        return &data_02113a40;
    }
    return &data_021252cc[data_0212513c.idx];
}

static inline u32 HasPal(const UnkTmp_020c2338 *t) {
    return t->pal != 0xffffffff;
}

static inline void DrawCell(const void *cell, const UnkTmp_020c2338 *t) {
    if (HasPal(t)) {
        func_020c44b8(cell, t->pal);
    } else {
        func_020c444c(cell);
    }
}

static inline UnkAff_020c2338 *GetAffine(void) {
    UnkAff_020c2338 *a = 0;
    if (UseAffineCache()) {
        if (data_021260cc.cache) {
            a = data_02125ccc.tab[data_02125ccc.n];
            if (a == 0) {
                func_020c1fa8();
                a = &data_021258cc[data_021251cc[(u16)data_0212513c.idx].slot];
                data_02125ccc.tab[data_02125ccc.n] = a;
            }
        } else {
            func_020c1fa8();
            a = &data_021258cc[data_021251cc[(u16)data_0212513c.idx].slot];
        }
    }
    return a;
}

static inline void DrawAffine(const void *cell) {
    UnkAff_020c2338 *a = GetAffine();
    func_020c430c(CurMtx(), a);
    DrawCell(cell, &data_02113a38);
}

static inline void DrawPlain(UnkRnd_020c2338 *rnd, const void *cell) {
    func_020c431c(rnd, data_0212514c[data_0212513c.idx]);
    func_020c42d4(CurMtx());
    DrawCell(cell, &data_02113a38);
}

void func_020c2338(const void *cell) {
    UnkRnd_020c2338 *rnd = data_0212513c.rnd;
    UnkCb_020c2338 *cb = rnd->list;
    if (rnd->flags & 2) {
        if (cb->affine) {
            DrawAffine(cell);
        } else {
            DrawPlain(rnd, cell);
        }
        return;
    }
    while (cb != 0) {
        if (cb->enabled) {
            if (cb->affine) {
                UnkRnd_020c2338 *r = data_0212513c.rnd;
                r->cur = cb;
                func_020c4320(r, cb);
                func_020c42cc(r, cb->x, cb->y);
                func_020c436c(r);
                DrawAffine(cell);
                data_0212513c.rnd->cur = 0;
                func_020c4414();
            } else {
                UnkRnd_020c2338 *r = data_0212513c.rnd;
                r->cur = cb;
                func_020c4320(r, cb);
                func_020c436c(r);
                DrawPlain(rnd, cell);
                data_0212513c.rnd->cur = 0;
                func_020c4414();
            }
        }
        cb = cb->next;
    }
}

#pragma thumb reset
