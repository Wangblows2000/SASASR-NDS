#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 key;
    volatile u32 rank;
    u32 key2;
    u8 padc[0x14];
} UnkEntry_0201fbb8;

typedef struct {
    u32 count;
    u8 pad4[4];
    UnkEntry_0201fbb8 tab[1];
} UnkStruct_0201fbb8;

void ResultList_RankByPoints(UnkStruct_0201fbb8 *p) {
    u32 k, i, j;
    for (i = 0; i < p->count; i++) {
        p->tab[i].rank = p->count;
    }
    for (k = 0; k < p->count; k++) {
        for (j = 0; j < p->count; j++) {
            if (p->tab[k].key2 >= p->tab[j].key2) {
                p->tab[k].rank = p->tab[k].rank - 1;
            }
        }
    }
}

#pragma thumb reset
