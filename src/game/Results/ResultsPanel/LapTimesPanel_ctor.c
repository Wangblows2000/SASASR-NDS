// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 pad1[0x27];
    s32 f28;
    s32 f2c[5];
    s32 f40[5];
    s32 f54[8];
    s32 f74[5][8];
} UnkStruct_0200d418;

void LapTimesPanel_ctor(UnkStruct_0200d418 *p) {
    s32 i;
    s32 j;
    p->f28 = 0;
    for (i = 0; i < 5; i++) {
        p->f40[i] = 0;
        p->f2c[i] = 0;
        for (j = 0; j < 8; j++) {
            p->f74[i][j] = 0;
        }
    }
    for (j = 0; j < 8; j++) {
        p->f54[j] = 0;
    }
    p->f0 = 0;
}

#pragma thumb reset
