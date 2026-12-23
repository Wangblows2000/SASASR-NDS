// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern u8 HudTimeDisplay_vtable[];
void Sprite_Unload(void *);
void _ZdlPv(void *);

typedef struct {
    void *vt;
    u8 pad4[0x14];
    void *obj;
    void *items[8];
} UnkStruct_0200b978;

UnkStruct_0200b978 *HudTimeDisplay_deletingDtor(UnkStruct_0200b978 *p) {
    s32 i;
    p->vt = HudTimeDisplay_vtable;
    if (p->obj != NULL) {
        Sprite_Unload(p->obj);
    }
    for (i = 0; i < 8; i++) {
        if (p->items[i] != NULL) {
            Sprite_Unload(p->items[i]);
        }
    }
    _ZdlPv(p);
    return p;
}

#pragma thumb reset
