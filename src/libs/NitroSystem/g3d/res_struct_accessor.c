#include <nitro/types.h>
#include "libs/NitroSystem/g3d/res_struct_accessor.h"
#include "libs/NitroSystem/g3d/kernel.h"

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */

static inline void *W44_DictByIdx(const W44ResDict *dict, u32 idx) {
    if (dict != NULL && idx < dict->numEntry) {
        const W44ResDictEntry *e = (const W44ResDictEntry *)((const u8 *)dict + dict->ofsEntry);
        return (void *)((u8 *)e + 4 + e->sizeUnit * idx);
    }
    return NULL;
}

static inline void *W44_DictNameByIdx(const W44ResDict *dict, u32 idx) {
    if (dict != NULL && idx < dict->numEntry) {
        const W44ResDictEntry *e = (const W44ResDictEntry *)((const u8 *)dict + dict->ofsEntry);
        return (void *)((u8 *)e + e->sizeHeader + idx * 16);
    }
    return NULL;
}

#pragma thumb on
void *NNS_G3dGetResDataByName(const W44ResDict *dict, const UnkName_020c6408 *name)
{
    if (name == NULL) {
        return NULL;
    }
    if (dict->numEntry < 16) {
        u32 i;
        u32 a = name->val[0];
        u32 b = name->val[1];
        u32 c = name->val[2];
        u32 d = name->val[3];
        for (i = 0; i < dict->numEntry; i++) {
            const UnkName_020c6408 *nm = (const UnkName_020c6408 *)W44_DictNameByIdx(dict, i);
            if (nm->val[0] == a && nm->val[1] == b && nm->val[2] == c && nm->val[3] == d) {
                return W44_DictByIdx(dict, i);
            }
        }
    } else {
        const NNSG3dResDictTreeNode *base = (const NNSG3dResDictTreeNode *)((const u8 *)dict + 8);
        const NNSG3dResDictTreeNode *p;
        const NNSG3dResDictTreeNode *x;
        const UnkName_020c6408 *nm;

        if (base->idxLeft != 0) {
            p = base;
            x = &base[base->idxLeft];
            while (p->refBit > x->refBit) {
                s32 bit = x->refBit;
                p = x;
                x = &base[(&x->idxLeft)[(name->val[bit >> 5] >> (bit & 31)) & 1]];
            }
            nm = (const UnkName_020c6408 *)W44_DictNameByIdx(dict, x->idxEntry);
            if (nm->val[0] == name->val[0] && nm->val[1] == name->val[1] && nm->val[2] == name->val[2] && nm->val[3] == name->val[3]) {
                return W44_DictByIdx(dict, x->idxEntry);
            }
        }
    }
    return NULL;
}

s32 NNS_G3dGetMdlSet(u8 *p0) {
    return ((s32)p0 + *(u32 *)((u8 *)p0 + *(u16 *)((u8 *)p0 + 0xc)));
}

s32 NNS_G3dGetTex(u8 *p0) {
    s32 t0 = ((s32)p0 + *(u16 *)((u8 *)p0 + 0xc));
    if (*(u16 *)((u8 *)p0 + 0xe) == 1) {
        if (*(u32 *)p0 == 0x30585442) {
            return ((s32)p0 + *(u32 *)t0);
        }
        return 0;
    }
    return ((s32)p0 + *(u32 *)((u8 *)t0 + 0x4));
}

#pragma thumb reset

