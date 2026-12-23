// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkVObj_02061b64 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
};

struct UnkSub_02061b64 {
    u32 f0;
    u32 f4;
    void *f8;
    void *fc;
    u8 pad10[0x1c - 0x10];
    u32 f1c;
};

struct UnkRes_02061b64 {
    u32 f0;
    u32 f4;
    UnkSub_02061b64 *f8;
    u8 *fc;
};

struct UnkStruct_02061b64 {
    void *vtbl;
    u8 pad4[0x30 - 4];
    u8 f30[0x4e - 0x30];
    u16 f4e;
    u8 pad50[0x68 - 0x50];
    s32 f68;
    u8 pad6c[0xc8 - 0x6c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    UnkRes_02061b64 *fd0;
    void *fd4;
    u8 padd8[0xe4 - 0xd8];
    void *fe4;
    u8 pade8[0x11c - 0xe8];
    UnkSub_02061b64 *f11c;
    UnkVObj_02061b64 **f120;
};

extern "C" {
extern u8 UiGroup_vtable[];
extern u8 gUiObjects[];
extern u8 gUiCreateScreen;
void UiObject_ctor(UnkStruct_02061b64 *o, UnkRes_02061b64 *res);
void *_Znam(u32 size);
void *UiKeyframeBank_FindTrack(void *tbl, u32 key);
void *UiObjectRegistry_Find(void *reg, u32 key);
void UiObject_InitState(UnkStruct_02061b64 *o, UnkRes_02061b64 *res);
void *UiKeyframeTrack_GetKeyframe(void *a, s32 b);
void UiKeyframe_Copy(void *a, void *b);
}

#pragma thumb on
extern "C" UnkStruct_02061b64 *UiGroup_ctor(UnkStruct_02061b64 *o, UnkRes_02061b64 *res) {
    u32 i;
    UiObject_ctor(o, res);
    o->vtbl = UiGroup_vtable;
    o->fd0 = res;
    o->f11c = res->f8;
    if (o->f11c->f1c != 0) {
        o->f120 = (UnkVObj_02061b64 **)_Znam(o->f11c->f1c << 2);
        for (i = 0; i < o->f11c->f1c; i++) {
            o->f120[i] = 0;
        }
    } else {
        o->f120 = (UnkVObj_02061b64 **)_Znam(4);
        o->f120[0] = 0;
    }
    o->f11c->f8 = UiKeyframeBank_FindTrack(o->fd0->fc + 0x2ac, o->f11c->f0);
    o->fd4 = o->f11c->f8;
    o->mode = gUiCreateScreen;
    for (i = 0; i < o->f11c->f1c; i++) {
        if (o->f120[i] != NULL) {
            o->f120[i]->v28();
        }
    }
    o->f11c->fc = UiObjectRegistry_Find(gUiObjects, o->f11c->f4);
    o->fe4 = o->f11c->fc;
    UiObject_InitState(o, res);
    ((UnkVObj_02061b64 *)o)->v28();
    o->fc8 = 0;
    o->b3 = 0;
    UiKeyframe_Copy(o->f30, UiKeyframeTrack_GetKeyframe(o->fd4, 0));
    o->f68 = 0;
    o->fcf = 0;
    o->b4 = 1;
    o->fcc = o->f4e;
    return o;
}
#pragma thumb reset
