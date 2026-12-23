// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 SignalStrengthIcon_vtable[];
extern u8 Drawable_vtable[];
extern u8 gRenderList[];

typedef struct UnkObj_0200e20c {
    void (**vt)(struct UnkObj_0200e20c *);
    u8 pad4[0x24];
    u8 f28;
} UnkObj_0200e20c;

typedef struct {
    void *vt;
    u8 pad4[0xc];
    UnkObj_0200e20c *f10;
} UnkStruct_0200e20c;

void SpriteRenderer_ClearOam(void);
void AnimatedSprite_Unload(void *);
void RenderList_Remove(void *, void *);
void _ZdlPv(void *);

UnkStruct_0200e20c *SignalStrengthIcon_deletingDtor(UnkStruct_0200e20c *p) {
    p->vt = SignalStrengthIcon_vtable;
    SpriteRenderer_ClearOam();
    if (p->f10 != NULL) {
        p->f10->f28 = 0;
        p->f10->vt[3](p->f10);
        AnimatedSprite_Unload(p->f10);
        p->f10 = NULL;
    }
    p->vt = Drawable_vtable;
    RenderList_Remove(*(void **)gRenderList, p);
    _ZdlPv(p);
    return p;
}

#pragma thumb reset
