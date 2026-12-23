// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    void *vt;
    u8 pad4[0x14 - 4];
    void *f14;
    void *arr[10];
} UnkStruct_0200a178;

extern u8 HudAimStars_vtable[];
void Sprite_Unload(void *p);
void _ZdlPv(void *p);

#pragma thumb on
UnkStruct_0200a178 *HudAimStars_deletingDtor(UnkStruct_0200a178 *s) {
    s32 i;
    s->vt = HudAimStars_vtable;
    if (s->f14 != NULL) {
        Sprite_Unload(s->f14);
    }
    for (i = 0; i < 10; i++) {
        if (s->arr[i] != NULL) {
            Sprite_Unload(s->arr[i]);
        }
    }
    _ZdlPv(s);
    return s;
}
#pragma thumb reset
