#include <nitro/types.h>
#include <w44/resdict.h>

#pragma thumb on

typedef struct {
    u16 ofs;
    u8 num;
    u8 flag;
} UnkIdx_020c5e10;

typedef struct {
    u16 ofsTexDict;
    u16 ofsPlttDict;
} UnkMatSet_020c5e10;

typedef struct {
    u8 pad0[8];
    u32 ofsMat;
} UnkMdl_020c5e10;

static inline UnkMatSet_020c5e10 *GetMatSet(UnkMdl_020c5e10 *mdl) {
    if (mdl != NULL && mdl->ofsMat != 0) {
        return (UnkMatSet_020c5e10 *)((u8 *)mdl + mdl->ofsMat);
    }
    return NULL;
}

void NNS_G3dReleaseMdlPltt(UnkMdl_020c5e10 *mdl) {
    UnkMatSet_020c5e10 *ms = GetMatSet(mdl);
    W44ResDict *dict = (W44ResDict *)((u8 *)ms + ms->ofsPlttDict);
    u32 i;
    for (i = 0; i < dict->numEntry; i++) {
        UnkIdx_020c5e10 *e = (UnkIdx_020c5e10 *)W44_DictByIdx(dict, i);
        if (e->flag & 1) {
            e->flag &= ~1;
        }
    }
}

#pragma thumb reset
