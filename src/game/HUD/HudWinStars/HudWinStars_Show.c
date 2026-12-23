// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkObj_0200c400 {
    void (**vt)(struct UnkObj_0200c400 *);
} UnkObj_0200c400;

typedef struct {
    u8 pad0[0x20];
    UnkObj_0200c400 *obj;
} UnkEntry_0200c400;

typedef struct {
    void *vt;
    u8 pad4[3];
    u8 active;
    UnkEntry_0200c400 entries[16];
    void *ptrs[16];
    u32 f288;
} UnkStruct_0200c400;

void HudWinStars_Show(UnkStruct_0200c400 *p) {
    s32 i;
    for (i = 0; i < 16; i++) {
        p->entries[i].obj->vt[2](p->entries[i].obj);
    }

    p->active = 1;
}

#pragma thumb reset
