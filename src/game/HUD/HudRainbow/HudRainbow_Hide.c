// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkObj_0200b3c4 {
    void (**vt)(struct UnkObj_0200b3c4 *);
} UnkObj_0200b3c4;

typedef struct {
    u8 pad0[7];
    u8 active;
    u8 enabled;
    u8 pad9[0x23];
    UnkObj_0200b3c4 *items[4];
} UnkStruct_0200b3c4;

void HudRainbow_Hide(UnkStruct_0200b3c4 *p) {
    s32 i;
    if (p->enabled) {
        for (i = 0; i < 4; i++) {
            if (p->items[i] != NULL) {
                p->items[i]->vt[3](p->items[i]);
            }
        }
        p->active = 0;
    }
}

#pragma thumb reset
