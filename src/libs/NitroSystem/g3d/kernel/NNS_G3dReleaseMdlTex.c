#include <nitro/types.h>
#include <w44/resdict.h>

#pragma thumb on

typedef struct {
    u16 ofs;
    u8 num;
    u8 flag;
} UnkIdx_020c5ca4;

typedef struct {
    u16 ofsTexDict;
} UnkMatSet_020c5ca4;

typedef struct {
    u8 pad0[8];
    u32 ofsMat;
} UnkMdl_020c5ca4;

void releaseMdlTex_Internal_(UnkMatSet_020c5ca4 *m, UnkIdx_020c5ca4 *s);

static inline UnkMatSet_020c5ca4 *GetMatSet(UnkMdl_020c5ca4 *mdl) {
    if (mdl != NULL && mdl->ofsMat != 0) {
        return (UnkMatSet_020c5ca4 *)((u8 *)mdl + mdl->ofsMat);
    }
    return NULL;
}

void NNS_G3dReleaseMdlTex(UnkMdl_020c5ca4 *mdl) {
    UnkMatSet_020c5ca4 *ms = GetMatSet(mdl);
    W44ResDict *dict = (W44ResDict *)((u8 *)ms + ms->ofsTexDict);
    u32 i;
    for (i = 0; i < dict->numEntry; i++) {
        UnkIdx_020c5ca4 *e = (UnkIdx_020c5ca4 *)W44_DictByIdx(dict, i);
        if (e->flag & 1) {
            releaseMdlTex_Internal_(ms, e);
        }
    }
}

#pragma thumb reset
