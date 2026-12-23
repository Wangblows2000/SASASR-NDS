#include <nitro/types.h>

typedef struct {
    u32 v;
} Handle_020046e4;

typedef struct {
    s32 count;
    s32 offset;
} Track_020046e4;

typedef struct {
    Handle_020046e4 name;
    Track_020046e4 rot;
    Track_020046e4 tx;
    Track_020046e4 ty;
    Track_020046e4 sx;
    Track_020046e4 sy;
} AnmEntry_020046e4;

typedef struct {
    u8 pad0[8];
    s32 count;
    AnmEntry_020046e4 e[1];
} AnmHdr_020046e4;

typedef struct {
    u8 pad0[4];
    u32 id;
    u8 pad8[4];
    AnmHdr_020046e4 *hdr;
    u8 pad10[8];
    s32 *rotTbl;
    u8 pad1c[4];
    s32 *transTbl;
    u8 pad24[4];
    s32 *scaleTbl;
} Anm_020046e4;

typedef struct {
    fx32 frame;
    Anm_020046e4 *anm;
} AnmObj_020046e4;

typedef struct {
    u16 w;
    u16 h;
    u8 pad4[12];
} TexInfo_020046e4;

typedef struct {
    u8 pad0[0x38];
    TexInfo_020046e4 tex[1];
} MatTbl_020046e4;

typedef struct {
    u8 pad0[0xc];
    u8 done;
    u8 padd[0x18 - 0xd];
    u32 id;
    s32 frame;
    MatTbl_020046e4 *mat;
} Mdl_020046e4;

typedef struct {
    Mdl_020046e4 *mdl;
    u32 pad4;
} MdlSlot_020046e4;

typedef struct {
    u8 pad0[0x14];
    MdlSlot_020046e4 *slots;
    s32 cur;
} Owner_020046e4;

typedef struct {
    u32 id;
    s32 frame;
} State_020046e4;

extern fx32 sTexMtx[16];
extern const s16 FX_SinCosTable_[];

s32 ModelData_FindMaterial(Mdl_020046e4 *mdl, Handle_020046e4 name);
s32 ModelData_FindNextMaterial(Mdl_020046e4 *mdl, u32 start, Handle_020046e4 name);
void ModelData_SetTextureMatrix(Mdl_020046e4 *mdl, s32 idx, fx32 *mtx);

/* Changes register priority in the whole function; without it 159 bytes differ. */
#pragma opt_dead_assignments off

static inline Mdl_020046e4 *Cur_020046e4(Owner_020046e4 *own)
{
    return own->slots[own->cur].mdl;
}

static inline void GetState_020046e4(Mdl_020046e4 *mdl, State_020046e4 *st)
{
    st->id = mdl->id;
    st->frame = mdl->frame;
}

/* same helper shape as in ModelAnimState_Apply */
static inline void SetPair_020046e4(Mdl_020046e4 *mdl, const u32 *id, const u32 *frame)
{
    mdl->id = *id;
    mdl->frame = *frame;
}

static inline void SetDone_020046e4(Mdl_020046e4 *mdl, const u8 *v)
{
    mdl->done = *v;
}

/* header pointer advanced by i entries, so e[0] of the result is entry i.
 * The size must be signed: an unsigned i * size is not shared with &hdr->e[i]. */
static inline AnmHdr_020046e4 *At_020046e4(Anm_020046e4 *anm, s32 i)
{
    return (AnmHdr_020046e4 *)((u8 *)anm->hdr + i * (s32)sizeof(AnmEntry_020046e4));
}

static inline int Get_020046e4(s32 **tbl, Track_020046e4 *t, s32 frame)
{
    s32 n;
    s32 *p;
    s32 f;
    s32 off;

    n = t->count;
    off = t->offset;
    f = frame;
    p = *tbl;
    if (f >= n) {
        f = n - 1;
    }
    return p[off + f];
}

static inline void SinCos_020046e4(u16 a, u32 *s, u32 *c)
{
    *s = FX_SinCosTable_[(a >> 4) * 2];
    *c = FX_SinCosTable_[(a >> 4) * 2 + 1];
}

static inline fx32 Mul_020046e4(s32 a, s32 b)
{
    return (fx32)(((s64)a * b) >> 12);
}

/* texture SRT animation: writes the texture matrix of every animated material */
void TexAnimState_Apply(AnmObj_020046e4 *obj, Owner_020046e4 *own)
{
    s32 frame;
    s32 i;
    s32 m;
    s32 newId;
    s32 newFrame;
    Mdl_020046e4 *mdl;
    State_020046e4 want;
    State_020046e4 st;

    frame = obj->frame >> 12;
    mdl = Cur_020046e4(own);
    want.id = obj->anm->id;
    want.frame = frame;
    GetState_020046e4(mdl, &st);
    if (want.id == st.id && want.frame == st.frame) {
        return;
    }
    for (i = 0; i < obj->anm->hdr->count; i++) {
        m = ModelData_FindMaterial(Cur_020046e4(own), At_020046e4(obj->anm, i)->e[0].name);
        if (m >= 0) {
            s32 rot;
            u32 w;
            s32 sy;
            s32 sx;
            s32 ty;
            s32 tx;
            u32 h;
            Anm_020046e4 *anm = obj->anm;
            AnmEntry_020046e4 *e = &anm->hdr->e[i];

            tx = Get_020046e4(&anm->transTbl, &e->tx, frame);
            ty = Get_020046e4(&anm->transTbl, &e->ty, frame);
            sx = Get_020046e4(&anm->scaleTbl, &e->sx, frame);
            sy = Get_020046e4(&anm->scaleTbl, &e->sy, frame);
            rot = Get_020046e4(&anm->rotTbl, &e->rot, frame);
            w = Cur_020046e4(own)->mat->tex[m].w;
            h = Cur_020046e4(own)->mat->tex[m].h;

            if (rot == 0 && sx == 0x1000 && sy == 0x1000) {
                sTexMtx[0] = 0x1000;
                sTexMtx[1] = 0;
                sTexMtx[4] = 0;
                sTexMtx[5] = 0x1000;
                sTexMtx[12] = -(tx << 4) * w;
                sTexMtx[13] = (ty << 4) * h;
            } else {
                fx32 s;
                fx32 c;
                u16 idx = (u16)(((s64)rot * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
                fx32 sxs;
                fx32 sxc;
                fx32 sys;
                fx32 syc;

                SinCos_020046e4(idx, (u32 *)&s, (u32 *)&c);
                sxs = Mul_020046e4(sx, s);
                sxc = Mul_020046e4(sx, c);
                sys = Mul_020046e4(sy, s);
                syc = Mul_020046e4(sy, c);
                sTexMtx[0] = sxc;
                sTexMtx[1] = sys * -h / w;
                sTexMtx[4] = sxs * w / h;
                sTexMtx[5] = syc;
                sTexMtx[12] = ((sx - (sxs + sxc)) * w << 3) - w * (fx32)(((s64)sx * tx) >> 8);
                sTexMtx[13] = h * (fx32)(((s64)sy * ty) >> 8) + (h * (sys - syc - sy + 0x2000) << 3);
            }
            do {
                ModelData_SetTextureMatrix(Cur_020046e4(own), m, sTexMtx);
                m = ModelData_FindNextMaterial(Cur_020046e4(own), m, At_020046e4(obj->anm, i)->e[0].name);
            } while (m >= 0);
        }
    }
    {
        u8 done = 1;
        SetDone_020046e4(Cur_020046e4(own), &done);
    }
    newId = obj->anm->id;
    newFrame = frame;
    SetPair_020046e4(Cur_020046e4(own), (u32 *)&newId, (u32 *)&newFrame);
}

#pragma opt_dead_assignments reset
