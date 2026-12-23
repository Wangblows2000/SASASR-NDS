// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/textobj.h>

struct UnkStruct_020616f4_Sub {
    u32 f0;
    u32 f4;
    u32 f8;
    void *fc;
    void *f10;
    void *f14;
};

struct UnkStruct_020616f4_Res {
    u32 f0;
    u32 f4;
    UnkStruct_020616f4_Sub *f8;
    u8 *fc;
};

struct UnkStruct_020616f4 {
    void *vtbl;
    u8 pad4[0xca];
    u8 fce_lo : 6;
    u8 mode : 2;
    u8 fcf;
    UnkStruct_020616f4_Res *fd0;
    void *fd4;
    u8 padd8[0x7c];
    UnkStruct_020616f4_Sub *f154;
};

extern "C" {
extern u8 UiGouraudRect_vtable[];
extern u8 gUiObjects[];
extern u8 gUiCreateScreen;
void UiObject_ctor(UnkStruct_020616f4 *o, UnkStruct_020616f4_Res *res);
void *UiKeyframeBank_FindTrack(void *tbl, u32 key);
void *UiObjectRegistry_Find(void *reg, u32 key);
void UiObject_InitState(UnkStruct_020616f4 *o, UnkStruct_020616f4_Res *res);
}

#pragma thumb on
extern "C" UnkStruct_020616f4 *UiGouraudRect_ctor(UnkStruct_020616f4 *o, UnkStruct_020616f4_Res *res) {
    UnkStruct_020616f4_Sub *sub;
    UiObject_ctor(o, res);
    o->vtbl = UiGouraudRect_vtable;
    o->fd0 = res;
    sub = res->f8;
    o->f154 = sub;
    o->f154->fc = UiKeyframeBank_FindTrack(res->fc + 0x2ac, sub->f0);
    sub = o->f154;
    o->fd4 = sub->fc;
    o->f154->f14 = UiObjectRegistry_Find(gUiObjects, sub->f8);
    o->mode = gUiCreateScreen;
    UiObject_InitState(o, res);
    o->f154->f10 = UiObjectRegistry_Find(gUiObjects, o->f154->f4);
    ((W19TextObj *)o)->Fail();
    return o;
}
#pragma thumb reset
