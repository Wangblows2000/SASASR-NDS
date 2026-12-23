#include <nitro/types.h>

typedef struct {
    u32 key;
    volatile u32 rank;
    u8 pad8[0x18];
} UnkEntry_0201fb08;

typedef struct {
    u32 count;
    u8 pad4[4];
    UnkEntry_0201fb08 e[1];
} UnkList_0201fb08;

#pragma thumb on
static inline BOOL IsLE_0201fb08(const UnkEntry_0201fb08 *a, const UnkEntry_0201fb08 *b) {
    BOOL r = FALSE;
    if (a->key <= b->key) {
        r = TRUE;
    }
    return r;
}

void ResultList_RankByShortestTime(UnkList_0201fb08 *p) {
    u32 k, i, j;
    for (i = 0; i < p->count; i++) {
        p->e[i].rank = p->count;
    }
    for (k = 0; k < p->count; k++) {
        for (j = 0; j < p->count; j++) {
            if (IsLE_0201fb08(&p->e[k], &p->e[j])) {
                p->e[k].rank = p->e[k].rank - 1;
            }
        }
    }
}
#pragma thumb reset
