// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkObj_0200d608 {
    void (**vt)(struct UnkObj_0200d608 *);
} UnkObj_0200d608;

typedef struct {
    u8 active;
    u8 pad1[3];
    u32 count;
    u8 pad8[0x20];
    UnkObj_0200d608 *f28;
    UnkObj_0200d608 *f2c[5];
    UnkObj_0200d608 *f40[5];
    UnkObj_0200d608 *f54[8];
    UnkObj_0200d608 *f74[5][8];
} UnkStruct_0200d608;

void LapTimesPanel_Hide(UnkStruct_0200d608 *p);
void Sprite_Unload(void *);
void AnimatedSprite_Unload(void *);

void LapTimesPanel_dtor(UnkStruct_0200d608 *p) {
    s32 i;
    s32 j;
    s32 k;
    if (p->active) {
        LapTimesPanel_Hide(p);
    }
    if (p->f28 != NULL) {
        Sprite_Unload(p->f28);
    }
    for (j = 0; j < 8; j++) {
        if (p->f54[j] != NULL) {
            AnimatedSprite_Unload(p->f54[j]);
        }
    }
    for (i = 0; i < 5; i++) {
        if (p->f2c[i] != NULL) {
            Sprite_Unload(p->f2c[i]);
        }
        if (p->f40[i] != NULL) {
            Sprite_Unload(p->f40[i]);
        }
        for (k = 0; k < 8; k++) {
            if (p->f74[i][k] != NULL) {
                AnimatedSprite_Unload(p->f74[i][k]);
            }
        }
    }
}

#pragma thumb reset
