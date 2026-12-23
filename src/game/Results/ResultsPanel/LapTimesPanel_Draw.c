// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkObj_0200d7b8 {
    void (**vt)(struct UnkObj_0200d7b8 *);
} UnkObj_0200d7b8;

typedef struct {
    u8 active;
    u8 pad1[3];
    u32 count;
    u8 pad8[0x20];
    UnkObj_0200d7b8 *f28;
    UnkObj_0200d7b8 *f2c[5];
    UnkObj_0200d7b8 *f40[5];
    UnkObj_0200d7b8 *f54[8];
    UnkObj_0200d7b8 *f74[5][8];
} UnkStruct_0200d7b8;

void Sprite_Draw(void *);

void LapTimesPanel_Draw(UnkStruct_0200d7b8 *p) {
    u32 i;
    s32 j;
    s32 k;
    if (p->active) {
        Sprite_Draw(p->f28);
        for (j = 0; j < 8; j++) {
            Sprite_Draw(p->f54[j]);
        }
        for (i = 0; i < p->count; i++) {
            Sprite_Draw(p->f2c[i]);
            Sprite_Draw(p->f40[i]);
            for (k = 0; k < 8; k++) {
                Sprite_Draw(p->f74[i][k]);
            }
        }
    }
}

#pragma thumb reset
