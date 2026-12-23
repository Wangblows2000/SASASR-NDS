#include <nitro/types.h>
#include "game/HUD/HudWinStars.h"

typedef struct UnkEntry_0200c400 UnkEntry_0200c400;
typedef struct UnkEntry_0200c424 UnkEntry_0200c424;
typedef struct UnkObj_0200c400 UnkObj_0200c400;
typedef struct UnkObj_0200c424 UnkObj_0200c424;

struct UnkObj_0200c424 {
    void (**vt)(struct UnkObj_0200c424 *);
};

struct UnkEntry_0200c424 {
    u8 pad0[0x20];
    UnkObj_0200c424 *obj;
};

struct UnkObj_0200c400 {
    void (**vt)(struct UnkObj_0200c400 *);
};

struct UnkEntry_0200c400 {
    u8 pad0[0x20];
    UnkObj_0200c400 *obj;
};

#pragma thumb on

void HudWinStars_Show(HudWinStars *p) {
    s32 i;
    for (i = 0; i < 16; i++) {
        ((UnkEntry_0200c400 *)&p->stars)[i].obj->vt[2](((UnkEntry_0200c400 *)&p->stars)[i].obj);
    }

    p->isShown = 1;
}

void HudWinStars_Hide(HudWinStars *p) {
    s32 i;
    for (i = 0; i < 16; i++) {
        ((UnkEntry_0200c424 *)&p->stars)[i].obj->vt[3](((UnkEntry_0200c424 *)&p->stars)[i].obj);
    }
    p->activeCount = 0;
    p->isShown = 0;
}

void HudWinStars_RequestStars(u8 *p, s32 v)
{
    if (*(s32 *)(p + 0x290) < v)
        *(s32 *)(p + 0x290) = v;
}

void HudWinStars_StartStream(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x294) = p1;
    *(u32 *)((u8 *)p0 + 0x298) = p2;
}

void HudWinStars_StartBigBurst(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x29c) = p1;
}

#pragma thumb reset

