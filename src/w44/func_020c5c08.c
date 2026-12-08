#include <nitro/types.h>
#include <w44/resdict.h>

#pragma thumb on

typedef struct {
    u16 ofs;
    u8 num;
    u8 flag;
} UnkIdx_020c5c08;

typedef struct {
    u16 ofsTexDict;
} UnkMatSet_020c5c08;

typedef struct {
    u8 pad0[8];
    u32 ofsMat;
} UnkMdl_020c5c08;

typedef struct {
    u8 pad0[0x3c];
    W44ResDict dict;
} UnkTex_020c5c08;

void *func_020c6408(W44ResDict *dict, void *name);
void func_020c5abc(UnkMatSet_020c5c08 *m, UnkIdx_020c5c08 *e, UnkTex_020c5c08 *tex, void *data);

static inline UnkMatSet_020c5c08 *GetMatSet(UnkMdl_020c5c08 *mdl) {
    if (mdl != NULL && mdl->ofsMat != 0) {
        return (UnkMatSet_020c5c08 *)((u8 *)mdl + mdl->ofsMat);
    }
    return NULL;
}

BOOL func_020c5c08(UnkMdl_020c5c08 *mdl, UnkTex_020c5c08 *tex) {
    BOOL ok = TRUE;
    UnkMatSet_020c5c08 *ms = GetMatSet(mdl);
    W44ResDict *dict = (W44ResDict *)((u8 *)ms + ms->ofsTexDict);
    u32 i;
    for (i = 0; i < dict->numEntry; i++) {
        void *name = W44_DictNameByIdx(dict, i);
        void *data = tex != NULL ? func_020c6408(&tex->dict, name) : NULL;
        if (data != NULL) {
            UnkIdx_020c5c08 *e = (UnkIdx_020c5c08 *)W44_DictByIdx(dict, i);
            if (!(e->flag & 1)) {
                func_020c5abc(ms, e, tex, data);
            }
        } else {
            ok = FALSE;
        }
    }
    return ok;
}

#pragma thumb reset
