#include <nitro/types.h>
#include "libs/NitroSystem/g3d/kernel.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx_load3d.h"
#include "libs/NitroSystem/g2d/g2d_Screen.h"
#include "libs/NitroSystem/g3d/res_struct_accessor.h"

#pragma thumb on

s32 NNS_G3dTexGetRequiredSize(u8 *p0) {
    if ((s32)p0 != 0) {
        return (*(u16 *)((u8 *)p0 + 0xc) << 3);
    }
    return 0;
}

s32 NNS_G3dTex4x4GetRequiredSize(u8 *p0) {
    if ((s32)p0 != 0) {
        return (*(u16 *)((u8 *)p0 + 0x1c) << 3);
    }
    return 0;
}

void NNS_G3dTexSetTexKey(u8 *p0, s32 p1, s32 p2) {
    if ((s32)p1 != 0) {
        *(u32 *)((u8 *)p0 + 0x8) = p1;
    }
    if ((s32)p2 != 0) {
        *(u32 *)((u8 *)p0 + 0x18) = p2;
    }
}

void NNS_G3dTexLoad(NNSG3dResTex *t, BOOL begin) {
    u32 sz;
    if (begin) {
        GX_BeginLoadTex();
    }
    sz = t->texInfo.sizeTex << 3;
    if (sz != 0) {
        GX_LoadTex((u8 *)t + t->texInfo.ofsTex, (t->texInfo.vramKey & 0xffff) << 3, sz);
        t->texInfo.flag |= 1;
    }
    sz = t->tex4x4Info.sizeTex << 3;
    if (sz != 0) {
        u32 addr = (t->tex4x4Info.vramKey & 0xffff) << 3;
        u32 idx = t->tex4x4Info.ofsTexPlttIdx;
        GX_LoadTex((u8 *)t + t->tex4x4Info.ofsTex, addr, sz);
        GX_LoadTex((u8 *)t + idx, 0x20000 + ((addr & 0x1ffff) >> 1) + ((addr & 0x40000) >> 2), sz >> 1);
        t->tex4x4Info.flag |= 1;
    }
    if (begin) {
        GX_EndLoadTex();
    }
}

void NNS_G3dTexReleaseTexKey(UnkTex_020c5a34 *t, u32 *key0, u32 *key1) {
    if (key0 != NULL) {
        t->flags0 &= ~1;
        *key0 = t->key0;
        t->key0 = 0;
    }
    if (key1 != NULL) {
        t->flags1 &= ~1;
        *key1 = t->key1;
        t->key1 = 0;
    }
}

s32 NNS_G3dPlttGetRequiredSize(u8 *p0) {
    if ((s32)p0 != 0) {
        return (*(u16 *)((u8 *)p0 + 0x30) << 3);
    }
    return 0;
}

void NNS_G3dPlttSetPlttKey(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x2c) = p1;
}

void NNS_G3dPlttLoad(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        GX_BeginLoadTexPltt();
    }
    GX_LoadTexPltt((const void *)((s32)p0 + *(u32 *)((u8 *)p0 + 0x38)), ((u32)(*(u32 *)((u8 *)p0 + 0x2c) << 0x10) >> 0xd), (*(u16 *)((u8 *)p0 + 0x30) << 3));
    s32 t0 = *(u16 *)((u8 *)p0 + 0x32);
    s32 t1 = (1 | *(u16 *)((u8 *)p0 + 0x32));
    *(u16 *)((u8 *)p0 + 0x32) = t1;
    if ((s32)p1 != 0) {
        ((s32 (*)())GX_EndLoadTexPltt)(t1, t0);
    }
}

s32 NNS_G3dPlttReleasePlttKey(u8 *p0) {
    *(u16 *)((u8 *)p0 + 0x32) = (*(u16 *)((u8 *)p0 + 0x32) & ~1);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x2c);
    *(u32 *)((u8 *)p0 + 0x2c) = 0;
    return t0;
}

#pragma thumb reset

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */

static inline void *W44_DictByIdx(const W44ResDict *dict, u32 idx) {
    if (dict != NULL && idx < dict->numEntry) {
        const W44ResDictEntry *e = (const W44ResDictEntry *)((const u8 *)dict + dict->ofsEntry);
        return (void *)((u8 *)e + 4 + e->sizeUnit * idx);
    }
    return NULL;
}

static inline NNSG3dResMatData *GetMat_020c5abc(NNSG3dResMat *ms, u32 idx)
{
    if (ms != NULL) {
        u32 *p = (u32 *)W44_DictByIdx(&(*(W44ResDict *)&ms->dict), idx);
        if (p != NULL) {
            return (NNSG3dResMatData *)((u8 *)ms + *p);
        }
    }
    return NULL;
}

#pragma thumb on
void bindMdlTex_Internal_(NNSG3dResMat *ms, NNSG3dResDictTexToMatIdxData *e, UnkTex_020c5abc *tex, NNSG3dResDictTexData *data)
{
    u8 *list;
    u32 h;
    u32 ofs;
    u32 key;
    u32 i;

    list = (u8 *)ms + e->offset;

    if ((data->texImageParam & 0x1c000000) != 0x14000000) {
        ofs = (u16)tex->texKey & 0x1fffffff;
    } else {
        ofs = (u16)tex->tex4x4Key & 0x1fffffff;
    }

    for (i = 0; i < e->numIdx; i++) {
        NNSG3dResMatData *mat = GetMat_020c5abc(ms, list[i]);
        u32 w;
        mat->texImageParam |= data->texImageParam + ofs;
        w = data->extraParam & 0x7ff;
        h = (data->extraParam & (0x7ff << 11)) >> 11;
        if (w != mat->origWidth) {
            mat->magW = ((fx32 (*)(fx32, fx32))FX_Div)(w << 12, mat->origWidth << 12);
        } else {
            mat->magW = 0x1000;
        }
        if (h != mat->origHeight) {
            mat->magH = ((fx32 (*)(fx32, fx32))FX_Div)(h << 12, mat->origHeight << 12);
        } else {
            mat->magH = 0x1000;
        }
    }
    e->flag |= 1;
}
#pragma thumb reset

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */

#pragma thumb on

static inline NNSG3dResMatData *GetMat(NNSG3dResMat *m, u32 idx) {
    if (m != NULL) {
        u32 *p = (u32 *)W44_DictByIdx(&(*(W44ResDict *)&m->dict), idx);
        if (p != NULL) {
            return (NNSG3dResMatData *)((u8 *)m + *p);
        }
    }
    return NULL;
}

void releaseMdlTex_Internal_(NNSG3dResMat *m, NNSG3dResDictTexToMatIdxData *s) {
    u8 *tab = (u8 *)m + s->offset;
    u32 i;
    for (i = 0; i < s->numIdx; i++) {
        NNSG3dResMatData *d = GetMat(m, tab[i]);
        d->texImageParam &= 0xc00f0000;
        d->magW = 0x1000;
        d->magH = 0x1000;
    }
    s->flag &= ~1;
}

#pragma thumb reset

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */

static inline void *W44_DictNameByIdx(const W44ResDict *dict, u32 idx) {
    if (dict != NULL && idx < dict->numEntry) {
        const W44ResDictEntry *e = (const W44ResDictEntry *)((const u8 *)dict + dict->ofsEntry);
        return (void *)((u8 *)e + e->sizeHeader + idx * 16);
    }
    return NULL;
}

#pragma thumb on

static inline NNSG3dResMat *GetMatSet(UnkMdl_020c5c08 *mdl) {
    if (mdl != NULL && mdl->ofsMat != 0) {
        return (NNSG3dResMat *)((u8 *)mdl + mdl->ofsMat);
    }
    return NULL;
}

BOOL NNS_G3dBindMdlTex(UnkMdl_020c5c08 *mdl, UnkTex_020c5c08 *tex) {
    BOOL ok = TRUE;
    NNSG3dResMat *ms = GetMatSet(mdl);
    W44ResDict *dict = (W44ResDict *)((u8 *)ms + ms->ofsDictTexToMatList);
    u32 i;
    for (i = 0; i < dict->numEntry; i++) {
        void *name = W44_DictNameByIdx(dict, i);
        void *data = tex != NULL ? NNS_G3dGetResDataByName(&tex->dict, name) : NULL;
        if (data != NULL) {
            NNSG3dResDictTexToMatIdxData *e = (NNSG3dResDictTexToMatIdxData *)W44_DictByIdx(dict, i);
            if (!(e->flag & 1)) {
                bindMdlTex_Internal_(ms, e, (UnkTex_020c5abc *)tex, data);
            }
        } else {
            ok = FALSE;
        }
    }
    return ok;
}

#pragma thumb reset

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */

#pragma thumb on

static inline NNSG3dResMat *GetMatSet_NNS_G3dReleaseMdlTex(UnkMdl_020c5ca4 *mdl) {
    if (mdl != NULL && mdl->ofsMat != 0) {
        return (NNSG3dResMat *)((u8 *)mdl + mdl->ofsMat);
    }
    return NULL;
}

void NNS_G3dReleaseMdlTex(UnkMdl_020c5ca4 *mdl) {
    NNSG3dResMat *ms = GetMatSet_NNS_G3dReleaseMdlTex(mdl);
    W44ResDict *dict = (W44ResDict *)((u8 *)ms + ms->ofsDictTexToMatList);
    u32 i;
    for (i = 0; i < dict->numEntry; i++) {
        NNSG3dResDictTexToMatIdxData *e = (NNSG3dResDictTexToMatIdxData *)W44_DictByIdx(dict, i);
        if (e->flag & 1) {
            releaseMdlTex_Internal_(ms, e);
        }
    }
}

#pragma thumb reset

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */

#pragma thumb on

void bindMdlPltt_Internal_(NNSG3dResMat *m, NNSG3dResDictTexToMatIdxData *s, UnkTex_020c5cf8 *tex, NNSG3dResDictPlttData *pl) {
    u8 *tab;
    u16 ofs;
    u16 base;
    u32 i;
    tab = (u8 *)m + s->offset;
    ofs = pl->offset;
    base = (u16)((u16)tex->key & 0x1fffffff);
    if (!(pl->flag & 1)) {
        ofs >>= 1;
        base >>= 1;
    }
    for (i = 0; i < s->numIdx; i++) {
        NNSG3dResMatData *d = GetMat(m, tab[i]);
        d->texPlttBase = (u16)(ofs + base);
    }
    s->flag |= 1;
}

#pragma thumb reset

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */

#pragma thumb on

static inline NNSG3dResMat *GetMatSet_NNS_G3dBindMdlPltt(UnkMdl_020c5d7c *mdl) {
    if (mdl != NULL && mdl->ofsMat != 0) {
        return (NNSG3dResMat *)((u8 *)mdl + mdl->ofsMat);
    }
    return NULL;
}

BOOL NNS_G3dBindMdlPltt(UnkMdl_020c5d7c *mdl, UnkTex_020c5d7c *tex) {
    BOOL ok = TRUE;
    NNSG3dResMat *ms = GetMatSet_NNS_G3dBindMdlPltt(mdl);
    W44ResDict *dict = (W44ResDict *)((u8 *)ms + ms->ofsDictPlttToMatList);
    u32 i;
    for (i = 0; i < dict->numEntry; i++) {
        void *name = W44_DictNameByIdx(dict, i);
        void *data = (tex != NULL && tex->ofsPlttDict != 0) ? NNS_G3dGetResDataByName((W44ResDict *)((u8 *)tex + tex->ofsPlttDict), name) : NULL;
        if (data != NULL) {
            NNSG3dResDictTexToMatIdxData *e = (NNSG3dResDictTexToMatIdxData *)W44_DictByIdx(dict, i);
            if (!(e->flag & 1)) {
                bindMdlPltt_Internal_(ms, e, (UnkTex_020c5cf8 *)tex, data);
            }
        } else {
            ok = FALSE;
        }
    }
    return ok;
}

#pragma thumb reset

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */

#pragma thumb on

static inline NNSG3dResMat *GetMatSet_NNS_G3dReleaseMdlPltt(UnkMdl_020c5e10 *mdl) {
    if (mdl != NULL && mdl->ofsMat != 0) {
        return (NNSG3dResMat *)((u8 *)mdl + mdl->ofsMat);
    }
    return NULL;
}

void NNS_G3dReleaseMdlPltt(UnkMdl_020c5e10 *mdl) {
    NNSG3dResMat *ms = GetMatSet_NNS_G3dReleaseMdlPltt(mdl);
    W44ResDict *dict = (W44ResDict *)((u8 *)ms + ms->ofsDictPlttToMatList);
    u32 i;
    for (i = 0; i < dict->numEntry; i++) {
        NNSG3dResDictTexToMatIdxData *e = (NNSG3dResDictTexToMatIdxData *)W44_DictByIdx(dict, i);
        if (e->flag & 1) {
            e->flag &= ~1;
        }
    }
}

#pragma thumb reset

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */

#pragma thumb on

static inline void *GetMdl(UnkMdlSet_020c5e68 *set, u32 idx) {
    if (set != NULL) {
        u32 *p = (u32 *)W44_DictByIdx(&set->dict, idx);
        if (p != NULL) {
            return (u8 *)set + *p;
        }
    }
    return NULL;
}

BOOL NNS_G3dBindMdlSet(UnkMdlSet_020c5e68 *set, void *tex) {
    BOOL ok = TRUE;
    u32 i;
    for (i = 0; i < set->dict.numEntry; i++) {
        void *mdl = GetMdl(set, i);
        ok &= NNS_G3dBindMdlTex(mdl, tex);
        ok &= NNS_G3dBindMdlPltt(mdl, tex);
    }
    return ok;
}

#pragma thumb reset

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */

#pragma thumb on

static inline void *GetMdl_NNS_G3dReleaseMdlSet(UnkMdlSet_020c5ed0 *set, u32 idx) {
    if (set != NULL) {
        u32 *p = (u32 *)W44_DictByIdx(&set->dict, idx);
        if (p != NULL) {
            return (u8 *)set + *p;
        }
    }
    return NULL;
}

void NNS_G3dReleaseMdlSet(UnkMdlSet_020c5ed0 *set) {
    u32 i;
    for (i = 0; i < set->dict.numEntry; i++) {
        void *mdl = GetMdl_NNS_G3dReleaseMdlSet(set, i);
        NNS_G3dReleaseMdlTex(mdl);
        NNS_G3dReleaseMdlPltt(mdl);
    }
}

#pragma thumb reset

