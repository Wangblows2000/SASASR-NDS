// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>
typedef struct {
    u8 pad0[8];
    u32 f8;
    u32 fc;
    u8 pad10[0xc];
    u32 f1c;
    u32 f20;
} UnkRec_020668f4;
typedef struct {
    u8 pad0[8];
    UnkRec_020668f4 *f8;
    u8 *fc;
} UnkArg_020668f4;
struct UnkObj_020668f4 {
    W20_VTABLE
    u8 pad4[0xce - 4];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
    u8 padcf;
    UnkArg_020668f4 *fd0;
    u32 fd4;
    u8 padd8[4];
    u8 *fdc;
    u8 pade0[4];
    u32 fe4;
    u8 pade8[0x11c - 0xe8];
    UnkRec_020668f4 *f11c;
    u8 f120;
    u8 f121;
    u16 f122;
};
extern "C" void UiObject_ctor(UnkObj_020668f4 *o);
extern "C" u32 UiKeyframeBank_FindTrack(u8 *p, u32 k);
extern "C" u32 UiObjectRegistry_Find(void *b, u32 k);
extern "C" void UiObject_InitState(UnkObj_020668f4 *o, UnkArg_020668f4 *a);
extern u8 UiTexture_vtable[];
extern u8 gUiObjects[];
extern u8 gUiCreateScreen;
#pragma thumb on
extern "C" UnkObj_020668f4 *UiTexture_ctor(UnkObj_020668f4 *o, UnkArg_020668f4 *a) {
    UiObject_ctor(o);
    *(void **)o = UiTexture_vtable;
    o->fdc = a->fc;
    o->fd0 = a;
    o->f11c = a->f8;
    o->f11c->f1c = UiKeyframeBank_FindTrack(a->fc + 0x2ac, o->f11c->f8);
    o->fd4 = o->f11c->f1c;
    o->f11c->f20 = UiObjectRegistry_Find(gUiObjects, o->f11c->fc);
    o->fe4 = o->f11c->f20;
    o->b6 = gUiCreateScreen;
    o->f121 = 0;
    o->f120 = 0;
    o->f122 = 0;
    UiObject_InitState(o, a);
    o->v34();
    return o;
}
#pragma thumb reset
