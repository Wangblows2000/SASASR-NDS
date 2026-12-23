// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkObj_0200baf8 {
    void (**vt)(struct UnkObj_0200baf8 *);
} UnkObj_0200baf8;

typedef struct {
    u8 pad0[7];
    u8 active;
    u8 pad8[0x10];
    UnkObj_0200baf8 *obj;
    UnkObj_0200baf8 *items[8];
} UnkStruct_0200baf8;

void HudTimeDisplay_Show(UnkStruct_0200baf8 *p) {
    s32 i;
    if (!p->active) {
        if (p->obj != NULL) {
            p->obj->vt[2](p->obj);
        }
        for (i = 0; i < 8; i++) {
            p->items[i]->vt[2](p->items[i]);
        }
        p->active = 1;
    }
}

#pragma thumb reset
