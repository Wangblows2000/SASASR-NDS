// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiGroup.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiMessageBox.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Math/UiMath.h"
#include "libs/NitroSDK/fx/fx_sincos.h"

typedef struct UnkInfo_0206202c UnkInfo_0206202c;
typedef struct UnkList_020625d4 UnkList_020625d4;
typedef struct UnkType_020625d4 UnkType_020625d4;
typedef struct UnkXf_0206202c UnkXf_0206202c;
typedef struct W19Copy W19Copy;

struct UnkInfo_0206202c {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
};

struct UnkXf_0206202c {
    s32 m[3][3];
    s32 tx;
    s32 ty;
    s32 f2c;
    u8 col[4];
};

struct W19Copy {
    u32 f0;
    u32 f4;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u16 f1c;
    u16 f1e;
    u32 f20;
    u32 f24;
};

struct UnkType_020625d4 {
    u8 pad0[4];
    u32 f4;
};

struct UnkList_020625d4 {
    u8 pad0[0x1c];
    u32 f1c;
};

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);
extern "C" void *_Znam(u32 size);

#pragma optimize_for_size on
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

struct UnkStruct_02061b64_UiGroup_ctor {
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
    UiGroupDef *f11c;
    UnkVObj_02061b64 **f120;
};

extern "C" {
}

#pragma thumb on
extern "C" UnkStruct_02061b64_UiGroup_ctor *UiGroup_ctor(UnkStruct_02061b64_UiGroup_ctor *o, UnkRes_02061b64 *res) {
    u32 i;
    ((void (*)(UnkStruct_02061b64_UiGroup_ctor *, UnkRes_02061b64 *))UiObject_ctor)(o, res);
    o->vtbl = UiGroup_vtable;
    o->fd0 = res;
    o->f11c = res->f8;
    if (o->f11c->childCount != 0) {
        o->f120 = (UnkVObj_02061b64 **)_Znam(o->f11c->childCount << 2);
        for (i = 0; i < o->f11c->childCount; i++) {
            o->f120[i] = 0;
        }
    } else {
        o->f120 = (UnkVObj_02061b64 **)_Znam(4);
        o->f120[0] = 0;
    }
    o->f11c->track = (UiKeyframeTrack *)UiKeyframeBank_FindTrack((UiKeyframeBank *)(o->fd0->fc + 0x2ac), o->f11c->trackKey);
    o->fd4 = o->f11c->track;
    o->mode = gUiCreateScreen;
    for (i = 0; i < o->f11c->childCount; i++) {
        if (o->f120[i] != NULL) {
            o->f120[i]->v28();
        }
    }
    o->f11c->pointer = (UiObject *)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), o->f11c->pointerKey);
    o->fe4 = o->f11c->pointer;
    UiObject_InitState((UnkStruct_020632c8 *)o, res);
    ((UnkVObj_02061b64 *)o)->v28();
    o->fc8 = 0;
    o->b3 = 0;
    UiKeyframe_Copy((UiKeyframe *)o->f30, (const UiKeyframe *)UiKeyframeTrack_GetKeyframe((u8 *)o->fd4, 0));
    o->f68 = 0;
    o->fcf = 0;
    o->b4 = 1;
    o->fcc = o->f4e;
    return o;
}

void UiKeyframe_Copy(UiKeyframe *d, const UiKeyframe *s) {
    d->key = s->key;
    d->frame = s->frame;
    d->r = s->r;
    d->g = s->g;
    d->b = s->b;
    d->a = s->a;
    d->x = s->x;
    d->y = s->y;
    d->scaleX = s->scaleX;
    d->scaleY = s->scaleY;
    d->unk_1c = s->unk_1c;
    d->isShown = s->isShown;
    d->rotation = s->rotation;
    d->depth = s->depth;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiGroup_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)UiGroup_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x120);
    if (t0 != 0) {
        _ZdaPv((void *)t0);
        *(u32 *)((u8 *)p0 + 0x120) = 0;
    }
    UiObject_dtorBase((UiObject *)p0);
    return (s32)p0;
}

s32 UiGroup_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)UiGroup_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x120);
    if (t0 != 0) {
        _ZdaPv((void *)t0);
        *(u32 *)((u8 *)p0 + 0x120) = 0;
    }
    UiObject_dtorBase((UiObject *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

#pragma optimize_for_size on
/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Child {
    virtual void c00();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void Set(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f); /* slot 4 (0x10) */
    virtual void c05();
    virtual void c06();
    virtual void c07();
    virtual void Stop(); /* slot 8 (0x20) */
    virtual void Start(); /* slot 9 (0x24) */
    virtual void c10();
    virtual void c11();
    virtual void Pause(); /* slot 12 (0x30) */
    virtual void Resume(); /* slot 13 (0x34) */
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void SetA(u32 a); /* slot 18 (0x48) */
    virtual void SetB(u32 a); /* slot 19 (0x4c) */
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual void c23();
    virtual void c24();
    virtual void c25();
    virtual void c26();
    virtual s32 GetSize(); /* slot 27 (0x6c) */
    virtual void Fail(); /* slot 28 (0x70) */
    virtual void c29();
    virtual void c30();
    virtual void c31();
    virtual void Reset(); /* slot 32 (0x80) */
    virtual void Notify(u32 a, u32 b); /* slot 33 (0x84) */
    virtual void SetParam(u32 a); /* slot 34 (0x88) */
    virtual void Hide(); /* slot 35 (0x8c) */
    virtual void c36();
    virtual void Update(); /* slot 37 (0x94) */
    u8 pad4[0xd4];
    void *fd8;
    u8 paddc[0x18];
    W19Child *ff4;
};

struct W19Group_UiGroup_ResolveLinks {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_ResolveLinks *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    UiGroupDef *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_ResolveLinks(W19Group_UiGroup_ResolveLinks *g) {
    u32 i;
    for (i = 0; i < g->res->childCount; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Reset();
        }
    }
    g->res->pointer = (UiObject *)(u32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), g->res->pointerKey);
    g->fe4 = (u32)g->res->pointer;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiObject_ResolveLinks(void) {
}

#pragma thumb reset

#pragma optimize_for_size on
/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_ReplaceFont {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_ReplaceFont *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_ReplaceFont(W19Group_UiGroup_ReplaceFont *g, u32 a, u32 b) {
    u32 i;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Notify(a, b);
        }
    }
}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_Init {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_Init *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    UiGroupDef *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_Init(W19Group_UiGroup_Init *g) {
    W19Child *prev = 0;
    u32 i;
    for (i = 0; i < g->res->childCount; i++) {
        UiObjectRegistry_Create((UiObjectRegistry *)((u8 *)&gUiObjects), g->res->childKeys[i], (u8 *)g->fd0->fc, g->mode);
        g->children[i] = (W19Child *)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), g->res->childKeys[i]);
        if (prev != NULL) {
            prev->ff4 = g->children[i];
        }
        prev = g->children[i];
        if (prev != NULL) {
            prev->fd8 = g;
        }
    }
}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_Shutdown {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_Shutdown *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    UiGroupDef *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_Shutdown(W19Group_UiGroup_Shutdown *g) {
    u32 i;
    for (i = 0; i < g->res->childCount; i++) {
        UiObjectRegistry_Destroy((UiObjectRegistry *)((u8 *)&gUiObjects), g->res->childKeys[i]);
    }
}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_StartAnim {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_StartAnim *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_StartAnim(W19Group_UiGroup_StartAnim *g, u32 a, u32 b, u32 c, u32 d, u32 e, u8 f) {
    u32 i;
    ((void (*)(W19Group_UiGroup_StartAnim *, u32, u32, u32, u32, u32, u8))UiObject_StartAnim)(g, a, b, c, d, e, f);
    if (f) {
        for (i = 0; i < g->res->count; i++) {
            W19Child *ch = g->children[i];
            if (ch != NULL) {
                ch->Set(g->f5c, g->f64, g->f60, d, e, 1);
            }
        }
    }
    g->shown = 1;
}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_PauseAnim {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_PauseAnim *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_PauseAnim(W19Group_UiGroup_PauseAnim *g) {
    u32 i;
    g->stopped = 0;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Stop();
        }
    }
}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_ResumeAnim {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_ResumeAnim *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_ResumeAnim(W19Group_UiGroup_ResumeAnim *g) {
    u32 i;
    g->stopped = 1;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Start();
        }
    }
}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_SetScene {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_SetScene *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_SetScene(W19Group_UiGroup_SetScene *g, u32 a) {
    u32 i;
    g->fe8 = a;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->SetParam(a);
        }
    }
}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_Update {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_Update *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_Update(W19Group_UiGroup_Update *g) {
    u32 i;
    g->shown = 0;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Hide();
        }
    }
    if (g->stopped) {
        g->OnStop();
    }
    if (g->b2 == 1 && !g->stopped) {
        g->OnShow();
    }
    g->Update();
}
#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#define W20_V8(a) virtual s32 v##a##0(...); virtual s32 v##a##1(...); virtual s32 v##a##2(...); virtual s32 v##a##3(...); \
    virtual s32 v##a##4(...); virtual s32 v##a##5(...); virtual s32 v##a##6(...); virtual s32 v##a##7(...);
#define W20_VTABLE \
    W20_V8(0) W20_V8(1) W20_V8(2) W20_V8(3) W20_V8(4) W20_V8(5) W20_V8(6) W20_V8(7)

struct W20Obj {
    W20_VTABLE
    u8 pad4[0x20];
    W20Node node;      /* +0x24 */
    u8 f30[0xb];       /* +0x30 */
    u8 f3b;
    s32 f3c;
    s32 f40;
    u8 pad44[0xa];
    u16 f4e;
    u8 pad50[8];
    u32 f58;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6c[0xc2 - 0x6c];
    u16 fc2;
    u8 padc4[4];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;         /* +0xce */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 fcf : 8;        /* +0xcf */
    u8 padd0[4];
    void *fd4;
    struct W20Obj *fd8;
    u8 paddc[4];
    struct W20Obj *fe0;
    u8 pade4[4];
    u8 *fe8;
    u8 padec[0xc];
    u8 ff8[4];
    u8 padfc[0x148 - 0xfc];
    s32 f148;
    s32 f14c;
};

struct UnkObj_0206202c {
    W20_VTABLE
    u8 pad4[0x34];
    u8 f38[4];
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    u8 pad4c[4];
    s32 f50;
    u8 pad54[0xd8 - 0x54];
    UnkObj_0206202c *fd8;
    u8 paddc[0x124 - 0xdc];
    UnkXf_0206202c xf;
};

#pragma thumb on
#pragma always_inline on
static inline s32 FxMul_0206202c(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

extern "C" void UiGroup_ComputeTransform(UnkObj_0206202c *o) {
    UnkInfo_0206202c *info;
    s32 c;
    s32 s;
    s32 sx;
    s32 sy;
    s32 a;
    s32 b;
    s32 w;
    s32 h;
    info = (UnkInfo_0206202c *)o->v31();
    c = 0x1000;
    s = 0;
    if (o->f50 != 0) {
        c = (s32)(FX_CosFx64c(o->f50) >> 20);
        s = (s32)(FX_SinFx64c(o->f50) >> 20);
    }
    sx = o->f48;
    a = o->f3c << 8;
    b = o->f40 * 0xc0;
    w = info->f14 << 8;
    h = info->f18 * 0xc0;
    sy = o->f44;
    o->xf.m[0][0] = FxMul_0206202c(c, sy);
    o->xf.m[0][1] = FxMul_0206202c(s, sx);
    o->xf.m[0][2] = 0;
    o->xf.m[1][0] = FxMul_0206202c(-s, sy);
    o->xf.m[1][1] = FxMul_0206202c(c, sx);
    o->xf.m[1][2] = 0;
    o->xf.m[2][0] = 0;
    o->xf.m[2][1] = 0;
    o->xf.m[2][2] = 0x1000;
    o->xf.tx = (a + w - FxMul_0206202c(FxMul_0206202c(w, c) + FxMul_0206202c(h, -s), sy) + 0x800) & 0xfffff000;
    o->xf.ty = (b + h - FxMul_0206202c(FxMul_0206202c(w, s) + FxMul_0206202c(h, c), sx) + 0x800) & 0xfffff000;
    o->xf.f2c = 0;
    o->xf.col[0] = o->f38[0];
    o->xf.col[1] = o->f38[1];
    o->xf.col[2] = o->f38[2];
    o->xf.col[3] = o->f38[3];
    if (o->fd8 != 0) {
        Mtx43_Concat((s32)&o->xf, (s32)&o->xf, (s32)&o->fd8->xf);
        o->xf.col[0] = UiRenderer_MulColor(o->xf.col[0], o->fd8->xf.col[0]);
        o->xf.col[1] = UiRenderer_MulColor(o->xf.col[1], o->fd8->xf.col[1]);
        o->xf.col[2] = UiRenderer_MulColor(o->xf.col[2], o->fd8->xf.col[2]);
        o->xf.col[3] = UiRenderer_MulColor(o->xf.col[3], o->fd8->xf.col[3]);
        o->f38[0] = o->xf.col[0];
        o->f38[1] = o->xf.col[1];
        o->f38[2] = o->xf.col[2];
        o->f38[3] = o->xf.col[3];
    }
}
#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma thumb on

s32 UiGroup_GetDef(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x11c);
}

s32 UiGroup_Draw(void) {
    return 1;
}

void UiGroup_AddToDrawList(void) {
}

void UiGroup_RemoveFromDrawList(void) {
}

#pragma thumb reset

#pragma optimize_for_size on
/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_GetSize {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_GetSize *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" s32 UiGroup_GetSize(W19Group_UiGroup_GetSize *g) {
    u32 i;
    s32 total = 0;
    total += sizeof(W19Group_UiGroup_GetSize);
    for (i = 0; i < g->res->count; i++) {
        total += g->children[i]->GetSize();
    }
    return total;
}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_Show {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_Show *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_Show(W19Group_UiGroup_Show *g, u32 a) {
    u32 i;
    g->b0 = 1;
    if (a) {
        for (i = 0; i < g->res->count; i++) {
            W19Child *c = g->children[i];
            if (c != NULL) {
                c->SetA(a);
            }
        }
    }
    g->b0 = 1;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiGroup_ShowAll(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x48))(p0, 1);
}

#pragma thumb reset

#pragma optimize_for_size on
/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_Hide {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_Hide *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_Hide(W19Group_UiGroup_Hide *g, u32 a) {
    u32 i;
    if (a) {
        for (i = 0; i < g->res->count; i++) {
            W19Child *c = g->children[i];
            if (c != NULL) {
                c->SetB(a);
            }
        }
    }
    g->b0 = 0;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiGroup_HideAll(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x4c))(p0, 1);
}

#pragma thumb reset

#pragma optimize_for_size on
/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_Reset {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    UiKeyframe f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_Reset *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};
#pragma thumb on
extern "C" void UiGroup_Reset(W19Group_UiGroup_Reset *g) {
    u32 i;

    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Fail();
        }
    }
    g->fc8 = 0;
    g->stopped = 0;
    ((void (*)(UiKeyframe *, const void *))UiKeyframe_Copy)(&g->f30, ((void * (*)(void *, u32))UiKeyframeTrack_GetKeyframe)(g->fd4, 0));
    g->f68 = 0;
    g->fcf = 0;
    g->shown = 1;
    g->fcc = g->f30.isShown;
    g->Update();
    g->OnShow();
}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_MarkDirty {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_MarkDirty *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_MarkDirty(W19Group_UiGroup_MarkDirty *g) {
    u32 i;
    g->shown = 1;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Hide();
        }
    }

}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_UpdateTransform {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_UpdateTransform *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};
#pragma thumb on
extern "C" void UiGroup_UpdateTransform(W19Group_UiGroup_UpdateTransform *g) {
    u32 i;
    UiGroup_ComputeTransform((UnkObj_0206202c *)g);
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Update();
        }
    }

}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_Enable {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_Enable *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_Enable(W19Group_UiGroup_Enable *g) {
    u32 i;
    g->b5 = 0;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Pause();
        }
    }

}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_Disable {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_Disable *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" void UiGroup_Disable(W19Group_UiGroup_Disable *g) {
    u32 i;
    g->OnShow();
    g->b5 = 1;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Resume();
        }
    }

}
#pragma thumb reset

/* Object owning a list of child objects (0x02061d58..0x02061e70): resource
 * at +0x11c (count +0x1c, keys +0x20), child array at +0x120. Children are
 * looked up in the registry gUiObjects. */

struct W19Group_UiGroup_IsShownByAnim {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void OnShow(); /* slot 17 (0x44) */
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void Update(); /* slot 37 (0x94) */
    virtual void g38();
    virtual void OnStop(); /* slot 39 (0x9c) */
    u8 pad4[0x2c];
    W19Copy f30;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u8 pad6c[0x5c];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 stopped : 1;
    u8 shown : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    W19GroupFd0 *fd0;
    void *fd4;
    W19Group_UiGroup_IsShownByAnim *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" BOOL UiGroup_IsShownByAnim(W19Group_UiGroup_IsShownByAnim *g) {
    if (g->parent != NULL) {
        if (g->fcc == 0) {
            return FALSE;
        }
        return UiGroup_IsShownByAnim(g->parent);
    }
    if (g->fcc != 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiGroup_GetPosition(s32 p0, u8 *p1) {
    *(u32 *)p1 = *(u32 *)((u8 *)p0 + 0x148);
    *(u32 *)((u8 *)p1 + 0x4) = *(u32 *)((u8 *)p0 + 0x14c);
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma always_inline on

struct UnkObj_020625d4 {
    W20_VTABLE
    u8 pad4[0xce - 4];
    u8 b0 : 1;
    u8 b1 : 7;
    u8 padcf;
    UnkType_020625d4 *fd0;
    u8 padd4[0xf8 - 0xd4];
    UnkQuad_020625d4 ff8;
    UnkList_020625d4 *f11c;
    UnkObj_020625d4 **f120;
};

#pragma thumb on

static inline void Min_020625d4(s32 &a, const s32 &b) {
    if (a > b) {
        a = b;
    }
}

static inline void Max_020625d4(s32 &a, const s32 &b) {
    if (a < b) {
        a = b;
    }
}

extern "C" void UiGroup_GetBounds(UnkObj_020625d4 *o, UnkQuad_020625d4 *out) {
    BOOL found;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
    s32 x3;
    s32 y3;
    u32 i;
    UnkObj_020625d4 *e;
    UnkQuad_020625d4 q;
    /* 999999.0 in fx32 overflows, so the initial min/max have swapped signs. */
    x0 = (s32)0xf423f000;
    y0 = (s32)0xf423f000;
    x1 = 0x0bdc1000;
    y1 = (s32)0xf423f000;
    x2 = 0x0bdc1000;
    y2 = 0x0bdc1000;
    x3 = (s32)0xf423f000;
    y3 = 0x0bdc1000;
    found = FALSE;
    for (i = 0; i < o->f11c->f1c; i++) {
        e = o->f120[i];
        if (e != NULL && e->b0 && e->fd0->f4 != 0x4247534d && e->fd0->f4 != 0x54524150) {
            e->v46(&e->ff8);
            q = e->ff8;
            if (q.f20 != 0) {
                found = TRUE;
                Min_020625d4(x0, q.p0.x);
                Max_020625d4(x1, q.p1.x);
                Max_020625d4(x2, q.p2.x);
                Min_020625d4(x3, q.p3.x);
                Min_020625d4(y0, q.p0.y);
                Min_020625d4(y1, q.p1.y);
                Max_020625d4(y2, q.p2.y);
                Max_020625d4(y3, q.p3.y);
            }
        }
    }
    if (found) {
        out->p0.x = x0;
        out->p1.x = x1;
        out->p2.x = x2;
        out->p3.x = x3;
        out->p0.y = y0;
        out->p1.y = y1;
        out->p2.y = y2;
        out->p3.y = y3;
        out->f20 = o->b0;
        out->f22 = o->v32();
    } else {
        out->p0.x = -1;
        out->p0.y = -1;
        out->p1.x = -1;
        out->p1.y = -1;
        out->p2.x = -1;
        out->p2.y = -1;
        out->p3.x = -1;
        out->p3.y = -1;
        out->f20 = 0;
    }
}
#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma thumb on

s32 UiGroup_GetLayer(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x10);
}

#pragma thumb reset

