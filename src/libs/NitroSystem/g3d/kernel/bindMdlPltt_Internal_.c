#include <nitro/types.h>
#include <w44/resdict.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    W44ResDict dict;
} UnkMat_020c5cf8;

typedef struct {
    u8 pad0[0x1c];
    u16 plttBase;
} UnkMatData_020c5cf8;

typedef struct {
    u16 ofs;
    u8 num;
    u8 flag;
} UnkIdx_020c5cf8;

typedef struct {
    u8 pad0[0x2c];
    u32 key;
} UnkTex_020c5cf8;

typedef struct {
    u16 ofs;
    u16 flag;
} UnkPltt_020c5cf8;

static inline UnkMatData_020c5cf8 *GetMat(UnkMat_020c5cf8 *m, u32 idx) {
    if (m != NULL) {
        u32 *p = (u32 *)W44_DictByIdx(&m->dict, idx);
        if (p != NULL) {
            return (UnkMatData_020c5cf8 *)((u8 *)m + *p);
        }
    }
    return NULL;
}

void bindMdlPltt_Internal_(UnkMat_020c5cf8 *m, UnkIdx_020c5cf8 *s, UnkTex_020c5cf8 *tex, UnkPltt_020c5cf8 *pl) {
    u8 *tab;
    u16 ofs;
    u16 base;
    u32 i;
    tab = (u8 *)m + s->ofs;
    ofs = pl->ofs;
    base = (u16)((u16)tex->key & 0x1fffffff);
    if (!(pl->flag & 1)) {
        ofs >>= 1;
        base >>= 1;
    }
    for (i = 0; i < s->num; i++) {
        UnkMatData_020c5cf8 *d = GetMat(m, tab[i]);
        d->plttBase = (u16)(ofs + base);
    }
    s->flag |= 1;
}

#pragma thumb reset
