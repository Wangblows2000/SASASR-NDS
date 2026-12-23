#include <nitro/types.h>

#pragma thumb on
#pragma opt_dead_assignments off

typedef struct UnkStruct_020c1390 {
    u16 n;
    u16 pad;
    void **tab;
} UnkStruct_020c1390;

static inline void UnpackEntry_020c1390(UnkStruct_020c1390 *s, u32 idx) {
    *(u32 *)&s->tab[idx] = (u32)((u8 *)s + *(u32 *)&s->tab[idx]);
}

/* Turn the file offsets of the table into pointers. */
void NNSi_G2dUnpackUserExCellAttrBank(UnkStruct_020c1390 *s) {
    u16 i;
    s->tab = (void **)((u32)s->tab + (u32)s);
    for (i = 0; i < s->n; i++) {
        UnpackEntry_020c1390(s, i);
    }
}

#pragma thumb reset
