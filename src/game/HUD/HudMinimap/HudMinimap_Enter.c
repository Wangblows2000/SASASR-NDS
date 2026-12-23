// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_0200cf84 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    u8 pad4[0x2c];
    void *obj;
};

struct UnkList_0200cf84 {
    void *f0;
    u8 pad4[0x18];
    s32 count;
    s32 cap;
    void **items;
};

extern "C" {

extern UnkList_0200cf84 *gMinimap;

void MinimapBackground_LoadGraphics(void *);
void MinimapItem_Show(void *);

void HudMinimap_Enter(UnkStruct_0200cf84 *p) {
    UnkList_0200cf84 *list;
    s32 i;
    if (p->obj != NULL) {
        MinimapBackground_LoadGraphics(p->obj);
    }
    list = gMinimap;
    for (i = 0; i < list->count; i++) {
        MinimapItem_Show(list->items[i]);
    }
    MinimapItem_Show(list->f0);
    p->v8();
}

}

#pragma thumb reset
