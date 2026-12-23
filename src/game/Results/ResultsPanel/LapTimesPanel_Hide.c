// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkObj_0200d754 {
    void (**vt)(struct UnkObj_0200d754 *);
} UnkObj_0200d754;

typedef struct {
    u8 active;
    u8 pad1[3];
    u32 count;
    u8 pad8[0x20];
    UnkObj_0200d754 *f28;
    UnkObj_0200d754 *f2c[5];
    UnkObj_0200d754 *f40[5];
    UnkObj_0200d754 *f54[8];
    UnkObj_0200d754 *f74[5][8];
} UnkStruct_0200d754;

void LapTimesPanel_Hide(UnkStruct_0200d754 *p) {
    u32 i;
    s32 j;
    s32 k;
    p->f28->vt[3](p->f28);
    for (j = 0; j < 8; j++) {
        p->f54[j]->vt[3](p->f54[j]);
    }
    for (i = 0; i < p->count; i++) {
        p->f2c[i]->vt[3](p->f2c[i]);
        p->f40[i]->vt[3](p->f40[i]);
        for (k = 0; k < 8; k++) {
            p->f74[i][k]->vt[3](p->f74[i][k]);
        }
    }
    p->active = 0;
}

#pragma thumb reset
