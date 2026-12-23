#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 key;
    volatile u32 rank;
    u8 pad8[0x18];
} UnkEntry_0201fb68;

typedef struct {
    u32 count;
    u8 pad4[4];
    UnkEntry_0201fb68 e[1];
} UnkList_0201fb68;

void ResultList_RankByLongestTime(UnkList_0201fb68 *p) {
    u32 k, i, j;
    for (i = 0; i < p->count; i++) {
        p->e[i].rank = p->count;
    }
    for (k = 0; k < p->count; k++) {
        for (j = 0; j < p->count; j++) {
            if (p->e[k].key >= p->e[j].key) {
                p->e[k].rank = p->e[k].rank - 1;
            }
        }
    }
}

#pragma thumb reset
