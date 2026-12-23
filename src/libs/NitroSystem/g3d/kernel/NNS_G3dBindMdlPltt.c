#include <nitro/types.h>
#include <w44/resdict.h>

#pragma thumb on

typedef struct {
    u16 ofs;
    u8 num;
    u8 flag;
} UnkIdx_020c5d7c;

typedef struct {
    u16 ofsTexDict;
    u16 ofsPlttDict;
} UnkMatSet_020c5d7c;

typedef struct {
    u8 pad0[8];
    u32 ofsMat;
} UnkMdl_020c5d7c;

typedef struct {
    u8 pad0[0x34];
    u16 ofsPlttDict;
} UnkTex_020c5d7c;

void *NNS_G3dGetResDataByName(W44ResDict *dict, void *name);
void bindMdlPltt_Internal_(UnkMatSet_020c5d7c *m, UnkIdx_020c5d7c *e, UnkTex_020c5d7c *tex, void *data);

static inline UnkMatSet_020c5d7c *GetMatSet(UnkMdl_020c5d7c *mdl) {
    if (mdl != NULL && mdl->ofsMat != 0) {
        return (UnkMatSet_020c5d7c *)((u8 *)mdl + mdl->ofsMat);
    }
    return NULL;
}

BOOL NNS_G3dBindMdlPltt(UnkMdl_020c5d7c *mdl, UnkTex_020c5d7c *tex) {
    BOOL ok = TRUE;
    UnkMatSet_020c5d7c *ms = GetMatSet(mdl);
    W44ResDict *dict = (W44ResDict *)((u8 *)ms + ms->ofsPlttDict);
    u32 i;
    for (i = 0; i < dict->numEntry; i++) {
        void *name = W44_DictNameByIdx(dict, i);
        void *data = (tex != NULL && tex->ofsPlttDict != 0) ? NNS_G3dGetResDataByName((W44ResDict *)((u8 *)tex + tex->ofsPlttDict), name) : NULL;
        if (data != NULL) {
            UnkIdx_020c5d7c *e = (UnkIdx_020c5d7c *)W44_DictByIdx(dict, i);
            if (!(e->flag & 1)) {
                bindMdlPltt_Internal_(ms, e, tex, data);
            }
        } else {
            ok = FALSE;
        }
    }
    return ok;
}

#pragma thumb reset
