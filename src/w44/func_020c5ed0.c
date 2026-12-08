#include <nitro/types.h>
#include <w44/resdict.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    W44ResDict dict;
} UnkMdlSet_020c5ed0;

void func_020c5ca4(void *mdl);
void func_020c5e10(void *mdl);

static inline void *GetMdl(UnkMdlSet_020c5ed0 *set, u32 idx) {
    if (set != NULL) {
        u32 *p = (u32 *)W44_DictByIdx(&set->dict, idx);
        if (p != NULL) {
            return (u8 *)set + *p;
        }
    }
    return NULL;
}

void func_020c5ed0(UnkMdlSet_020c5ed0 *set) {
    u32 i;
    for (i = 0; i < set->dict.numEntry; i++) {
        void *mdl = GetMdl(set, i);
        func_020c5ca4(mdl);
        func_020c5e10(mdl);
    }
}

#pragma thumb reset
