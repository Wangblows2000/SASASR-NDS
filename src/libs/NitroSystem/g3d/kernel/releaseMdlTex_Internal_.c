#include <nitro/types.h>
#include <w44/resdict.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    W44ResDict dict;
} UnkMat_020c5ba0;

typedef struct {
    u8 pad0[0x14];
    u32 flag;
    u8 pad18[0xc];
    s32 sx;
    s32 sy;
} UnkMatData_020c5ba0;

typedef struct {
    u16 ofs;
    u8 num;
    u8 flag;
} UnkIdx_020c5ba0;

static inline UnkMatData_020c5ba0 *GetMat(UnkMat_020c5ba0 *m, u32 idx) {
    if (m != NULL) {
        u32 *p = (u32 *)W44_DictByIdx(&m->dict, idx);
        if (p != NULL) {
            return (UnkMatData_020c5ba0 *)((u8 *)m + *p);
        }
    }
    return NULL;
}

void releaseMdlTex_Internal_(UnkMat_020c5ba0 *m, UnkIdx_020c5ba0 *s) {
    u8 *tab = (u8 *)m + s->ofs;
    u32 i;
    for (i = 0; i < s->num; i++) {
        UnkMatData_020c5ba0 *d = GetMat(m, tab[i]);
        d->flag &= 0xc00f0000;
        d->sx = 0x1000;
        d->sy = 0x1000;
    }
    s->flag &= ~1;
}

#pragma thumb reset
