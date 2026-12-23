// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 HudWinStars_vtable[];
void Sprite_Unload(void *);


typedef struct {
    u8 pad0[0x20];
    void *obj;
} UnkEntry_0200bdcc;

typedef struct {
    void *vt;
    u8 pad4[4];
    UnkEntry_0200bdcc entries[16];
} UnkStruct_0200bdcc;

UnkStruct_0200bdcc *HudWinStars_dtor(UnkStruct_0200bdcc *p) {
    s32 i;
    p->vt = HudWinStars_vtable;
    for (i = 0; i < 16; i++) {
        if (p->entries[i].obj != NULL) {
            Sprite_Unload(p->entries[i].obj);
        }
    }

    return p;
}

#pragma thumb reset
