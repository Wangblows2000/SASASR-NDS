// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    void *vt;
    u8 pad4[0x2c - 4];
    void *objs[4];
} UnkStruct_0200a7e4;

extern u8 HudBoostLines_vtable[];
void Sprite_Unload(void *p);
void _ZdlPv(void *p);

#define REG_BLDCNT (*(vu16 *)0x04000050)

#pragma thumb on
UnkStruct_0200a7e4 *HudBoostLines_deletingDtor(UnkStruct_0200a7e4 *s) {
    s32 i;
    s->vt = HudBoostLines_vtable;
    for (i = 0; i < 4; i++) {
        if (s->objs[i] != NULL) {
            Sprite_Unload(s->objs[i]);
        }
    }
    REG_BLDCNT = 0;
    _ZdlPv(s);
    return s;
}
#pragma thumb reset
