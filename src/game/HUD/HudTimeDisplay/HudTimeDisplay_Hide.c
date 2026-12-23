// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkObj_0200bb28 {
    void (**vt)(struct UnkObj_0200bb28 *);
} UnkObj_0200bb28;

typedef struct {
    u8 pad0[7];
    u8 active;
    u8 pad8[0x10];
    UnkObj_0200bb28 *obj;
    UnkObj_0200bb28 *items[8];
} UnkStruct_0200bb28;

void HudTimeDisplay_Hide(UnkStruct_0200bb28 *p) {
    s32 i;
    if (p->active) {
        if (p->obj != NULL) {
            p->obj->vt[3](p->obj);
        }
        for (i = 0; i < 8; i++) {
            p->items[i]->vt[3](p->items[i]);
        }
        p->active = 0;
    }
}

#pragma thumb reset
