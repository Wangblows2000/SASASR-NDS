// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u32 f0;
    u8 pad4[8];
    u32 fc;
    u32 f10;
    u32 f14;
    u8 pad18[8];
    u32 f20;
    u32 f24;
} UnkRec_020669d0;
typedef struct {
    u8 pad0[0xe0];
    u32 fe0;
    u32 fe4;
    u8 pade8[0x11c - 0xe8];
    UnkRec_020669d0 *f11c;
} UnkObj_020669d0;
extern "C" u32 UiObjectRegistry_Find(void *b, u32 k);
extern "C" u32 UiTextureList_FindTexture(void *b, u32 k);
extern u8 gUiObjects[];
extern u8 gUiTextures[];
#pragma thumb on
extern "C" void UiTexture_ResolveLinks(UnkObj_020669d0 *o) {
    if (o->f11c->f10 != 0) {
        o->f11c->f24 = UiObjectRegistry_Find(gUiObjects, o->f11c->f10);
        o->fe0 = o->f11c->f24;
    }
    o->f11c->f14 = UiTextureList_FindTexture(gUiTextures, o->f11c->f0);
    if (o->f11c->fc != 0) {
        o->f11c->f20 = UiObjectRegistry_Find(gUiObjects, o->f11c->fc);
        o->fe4 = o->f11c->f20;
    }
}
#pragma thumb reset
