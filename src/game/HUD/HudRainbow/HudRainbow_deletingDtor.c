// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern u8 HudRainbow_vtable[];
void Sprite_Unload(void *);
void _ZdlPv(void *);

typedef struct {
    void *vt;
    u8 pad[0x28];
    void *items[4];
} UnkStruct_0200b194;

UnkStruct_0200b194 *HudRainbow_deletingDtor(UnkStruct_0200b194 *p) {
    s32 i;
    p->vt = HudRainbow_vtable;
    for (i = 0; i < 4; i++) {
        if (p->items[i] != NULL) {
            Sprite_Unload(p->items[i]);
        }
    }
    *(vu16 *)0x04000050 = 0;
    _ZdlPv(p);
    return p;
}

#pragma thumb reset
