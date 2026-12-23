// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>
typedef struct {
    u32 f0;
    u32 f4;
} UnkRec_02066f08;
typedef struct {
    u8 pad0[8];
    UnkRec_02066f08 *f8;
    u8 *fc;
} UnkArg_02066f08;
struct UnkObj_02066f08 {
    W20_VTABLE
    u8 pad4[0x2c];
    u8 f30[0xd0 - 0x30];
    UnkArg_02066f08 *fd0;
    u32 fd4;
    u8 padd8[0x15c - 0xd8];
    UnkRec_02066f08 *f15c;
};
extern "C" void UiObject_ctor(UnkObj_02066f08 *o);
extern "C" u32 UiKeyframeBank_FindTrack(u8 *p, u32 k);
extern "C" u32 UiKeyframeTrack_GetKeyframe(u32 a, u32 b);
extern "C" void UiKeyframe_Copy(void *p, u32 v);
extern "C" void UiObject_InitState(UnkObj_02066f08 *o, UnkArg_02066f08 *a);
extern u8 UiPointer_vtable[];
#pragma thumb on
extern "C" UnkObj_02066f08 *UiPointer_ctor(UnkObj_02066f08 *o, UnkArg_02066f08 *a) {
    UiObject_ctor(o);
    *(void **)o = UiPointer_vtable;
    o->fd0 = a;
    o->f15c = a->f8;
    o->f15c->f4 = UiKeyframeBank_FindTrack(a->fc + 0x2ac, o->f15c->f0);
    o->fd4 = o->f15c->f4;
    UiKeyframe_Copy(o->f30, UiKeyframeTrack_GetKeyframe(o->fd4, 0));
    UiObject_InitState(o, a);
    o->v34();
    return o;
}
#pragma thumb reset
