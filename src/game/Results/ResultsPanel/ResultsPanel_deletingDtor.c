// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 ResultsPanel_vtable[];
extern void *gScreenManager;
extern u8 Drawable_vtable[];
extern u8 gRenderList[];

void LapTimesPanel_dtor(void *);
void _ZdlPv(void *);
void ScreenManager_DisableUi(void *);
void RenderList_Remove(void *, void *);

typedef struct {
    void *vt;
    u8 pad4[0xc];
    void *f10;
} UnkStruct_0200d9ec;

UnkStruct_0200d9ec *ResultsPanel_deletingDtor(UnkStruct_0200d9ec *p) {
    void *o;
    p->vt = ResultsPanel_vtable;
    o = p->f10;
    if (o != NULL) {
        LapTimesPanel_dtor(o);
        _ZdlPv(o);
    }
    ScreenManager_DisableUi(gScreenManager);
    p->vt = Drawable_vtable;
    RenderList_Remove(*(void **)gRenderList, p);
    _ZdlPv(p);
    return p;
}

#pragma thumb reset
