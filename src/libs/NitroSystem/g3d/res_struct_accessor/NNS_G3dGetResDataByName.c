#include <nitro/types.h>
#include <w44/resdict.h>

typedef struct {
    u32 val[4];
} UnkName_020c6408;

typedef struct {
    u8 refBit;
    u8 idxLeft;
    u8 idxRight;
    u8 idxEntry;
} UnkNode_020c6408;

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
        const UnkNode_020c6408 *base = (const UnkNode_020c6408 *)((const u8 *)dict + 8);
        const UnkNode_020c6408 *p;
        const UnkNode_020c6408 *x;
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
#pragma thumb reset
