#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *vt;       /* 0x00 */
    u8 pad4[3];
    u8 f7;
    s32 f8;
    s32 fc;
    s32 x;          /* 0x10 */
    s32 y;          /* 0x14 */
    s32 f18;
    s32 f1c;
    void *f20;
    void *f24;
} UnkObj_02009404;

extern u8 HudBattlePanel_vtable[];
void *_Znwm(u32 size);
void *HudBattleHealth_ctor(void *p);
void *HudTimeLimit_ctor(void *p);

/* Constructor (called from Hud_AddElement). f18/f1c are cleared before x/y are set. */
UnkObj_02009404 *HudBattlePanel_ctor(UnkObj_02009404 *o, const char *a, const char *b, const char *c, const char *d, s32 e, s32 x, s32 y) {
    void *p;
    o->vt = HudBattlePanel_vtable;
    o->f18 = 0;
    o->f1c = 0;
    o->x = x + 0x6000;
    o->y = y + 0x1d000;
    o->f8 = 0;
    o->fc = 0;
    o->f7 = 0;
    p = _Znwm(0x64);
    if (p != NULL) {
        p = HudBattleHealth_ctor(p);
    }
    o->f20 = p;
    p = _Znwm(0x24);
    if (p != NULL) {
        p = HudTimeLimit_ctor(p);
    }
    o->f24 = p;
    return o;
}

#pragma thumb reset
