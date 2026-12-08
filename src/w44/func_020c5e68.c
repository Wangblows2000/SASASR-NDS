#include <nitro/types.h>
#include <w44/resdict.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    W44ResDict dict;
} UnkMdlSet_020c5e68;

BOOL func_020c5c08(void *mdl, void *tex);
BOOL func_020c5d7c(void *mdl, void *tex);

static inline void *GetMdl(UnkMdlSet_020c5e68 *set, u32 idx) {
    if (set != NULL) {
        u32 *p = (u32 *)W44_DictByIdx(&set->dict, idx);
        if (p != NULL) {
            return (u8 *)set + *p;
        }
    }
    return NULL;
}

BOOL func_020c5e68(UnkMdlSet_020c5e68 *set, void *tex) {
    BOOL ok = TRUE;
    u32 i;
    for (i = 0; i < set->dict.numEntry; i++) {
        void *mdl = GetMdl(set, i);
        ok &= func_020c5c08(mdl, tex);
        ok &= func_020c5d7c(mdl, tex);
    }
    return ok;
}

#pragma thumb reset
