// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern u8 HudItemPanel_vtable[];
void Sprite_Unload(void *);


typedef struct {
    void *vt;
    u8 pad4[0x10];
    void *obj;
    void *items[20];
} UnkStruct_0200b478;

UnkStruct_0200b478 *HudItemPanel_dtor(UnkStruct_0200b478 *p) {
    s32 i;
    p->vt = HudItemPanel_vtable;
    if (p->obj != NULL) {
        Sprite_Unload(p->obj);
    }
    for (i = 0; i < 20; i++) {
        if (p->items[i] != NULL) {
            Sprite_Unload(p->items[i]);
        }
    }

    return p;
}

#pragma thumb reset
