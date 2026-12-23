// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 f4;
    void *f8;
    void *fc;
} UnkStruct_func_02062ff0_Sub;

typedef struct {
    u32 f0;
    u32 f4;
    UnkStruct_func_02062ff0_Sub *f8;
    u8 *fc;
} UnkStruct_func_02062ff0_Res;

typedef struct {
    void *vtbl;
    u8 pad4[0xca];
    u8 fce_lo : 6;
    u8 mode : 2;
    u8 fcf;
    UnkStruct_func_02062ff0_Res *fd0;
    void *fd4;
    u8 padd8[0xc];
    void *fe4;
    u8 pade8[0x34];
    UnkStruct_func_02062ff0_Sub *f11c;
} UnkStruct_func_02062ff0;

extern u8 UiMessageBox_vtable[];
extern u8 gUiObjects[];
extern u8 gUiCreateScreen;

void UiObject_ctor(UnkStruct_func_02062ff0 *o, UnkStruct_func_02062ff0_Res *res);
void *UiKeyframeBank_FindTrack(void *tbl, u32 key);
void *UiObjectRegistry_Find(void *reg, u32 key);
void UiObject_InitState(UnkStruct_func_02062ff0 *o, UnkStruct_func_02062ff0_Res *res);

#pragma thumb on
UnkStruct_func_02062ff0 *UiMessageBox_ctor(UnkStruct_func_02062ff0 *o, UnkStruct_func_02062ff0_Res *res) {
    UnkStruct_func_02062ff0_Sub *sub;
    UiObject_ctor(o, res);
    o->vtbl = UiMessageBox_vtable;
    o->fd0 = res;
    sub = res->f8;
    o->f11c = sub;
    o->f11c->f8 = UiKeyframeBank_FindTrack(res->fc + 0x2ac, sub->f0);
    sub = o->f11c;
    o->fd4 = sub->f8;
    o->f11c->fc = UiObjectRegistry_Find(gUiObjects, sub->f4);
    o->fe4 = o->f11c->fc;
    o->mode = gUiCreateScreen;
    UiObject_InitState(o, res);
    return o;
}
#pragma thumb reset
