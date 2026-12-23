// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 HudWinStars_vtable[];
void Sprite_Unload(void *);
void _ZdlPv(void *);

typedef struct {
    u8 pad0[0x20];
    void *obj;
} UnkEntry_0200bdf8;

typedef struct {
    void *vt;
    u8 pad4[4];
    UnkEntry_0200bdf8 entries[16];
} UnkStruct_0200bdf8;

UnkStruct_0200bdf8 *HudWinStars_deletingDtor(UnkStruct_0200bdf8 *p) {
    s32 i;
    p->vt = HudWinStars_vtable;
    for (i = 0; i < 16; i++) {
        if (p->entries[i].obj != NULL) {
            Sprite_Unload(p->entries[i].obj);
        }
    }
    _ZdlPv(p);
    return p;
}

#pragma thumb reset
