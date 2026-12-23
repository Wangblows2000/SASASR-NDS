#include <nitro/types.h>
#include <w44/resdict.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    W44ResDict dict;
} UnkMdlSet_020c5ed0;

void NNS_G3dReleaseMdlTex(void *mdl);
void NNS_G3dReleaseMdlPltt(void *mdl);

static inline void *GetMdl(UnkMdlSet_020c5ed0 *set, u32 idx) {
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
        void *mdl = GetMdl(set, i);
        NNS_G3dReleaseMdlTex(mdl);
        NNS_G3dReleaseMdlPltt(mdl);
    }
}

#pragma thumb reset
