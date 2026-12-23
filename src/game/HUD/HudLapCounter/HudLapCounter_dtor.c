// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    void *vt;
    u8 pad4[0x24 - 4];
    void *f24;
    void *objs[3];
} UnkStruct_0200ac34;

extern u8 HudLapCounter_vtable[];
void Sprite_Unload(void *p);


#pragma thumb on
UnkStruct_0200ac34 *HudLapCounter_dtor(UnkStruct_0200ac34 *s) {
    s32 i;
    s->vt = HudLapCounter_vtable;
    if (s->f24 != NULL) {
        Sprite_Unload(s->f24);
    }
    for (i = 0; i < 3; i++) {
        if (s->objs[i] != NULL) {
            Sprite_Unload(s->objs[i]);
        }
    }

    return s;
}
#pragma thumb reset
