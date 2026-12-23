// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiMessageBox.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiRenderer.h"

extern "C" void _ZdlPv(void *p);

#pragma optimize_for_size on
#pragma thumb on
UnkStruct_func_02062ff0 *UiMessageBox_ctor(UnkStruct_func_02062ff0 *o, UnkStruct_func_02062ff0_Res *res) {
    UnkStruct_func_02062ff0_Sub *sub;
    ((void (*)(UnkStruct_func_02062ff0 *, UnkStruct_func_02062ff0_Res *))UiObject_ctor)(o, res);
    o->vtbl = UiMessageBox_vtable;
    o->fd0 = res;
    sub = res->f8;
    o->f11c = sub;
    o->f11c->f8 = UiKeyframeBank_FindTrack((UiKeyframeBank *)(res->fc + 0x2ac), sub->f0);
    sub = o->f11c;
    o->fd4 = sub->f8;
    o->f11c->fc = UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), sub->f4);
    o->fe4 = o->f11c->fc;
    o->mode = gUiCreateScreen;
    UiObject_InitState((UnkStruct_020632c8 *)o, res);
    return o;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiMessageBox_ResolveLinks(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x3c);
    if (t0 != 0) {
        s32 t1 = (s32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x64) = t1;
    }
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x4);
    if (t2 != 0) {
        s32 t3 = (s32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), t2);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0xc) = t3;
        *(u32 *)((u8 *)p0 + 0xe4) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0xc);
    }
}

s32 UiMessageBox_dtor(s32 p0) {
    ((s32 (*)(...))UiObject_dtorBase)();
    return (s32)p0;
}

s32 UiMessageBox_deletingDtor(s32 p0) {
    ((s32 (*)(...))UiObject_dtorBase)();
    _ZdlPv((void *)p0);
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

struct W19Group_UiMessageBox_Draw {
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
    W19Group_UiMessageBox_Draw *parent;
    u8 paddc[8];
    u32 fe4;
    u32 fe8;
    u8 padec[0x30];
    W19GroupRes *res;
    W19Child **children;
    u8 pad124[0x34];
};

#pragma thumb on
extern "C" BOOL UiMessageBox_Draw(W19Group_UiMessageBox_Draw *g) {
    if (g->b0 && g->fcc != 0) {
        W19Group_UiMessageBox_Draw *p = g->parent;
        if (p != 0) {
            UiKeyframe *pc = &p->f30;
            if ((float)(g->f30.a * pc->a) == 0.0f) {
                return FALSE;
            }
            if (pc->isShown == 0) {
                return FALSE;
            }
        } else if (g->f30.a == 0) {
            return FALSE;
        }
        ((void (*)(UiKeyframe *, W19Group_UiMessageBox_Draw *, W19GroupRes *))UiRenderer_DrawMessageBox)(&g->f30, p, g->res);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiMessageBox_GetSize(void) {
    return 0x120;
}

s32 UiMessageBox_GetLayer(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x68);
}

s32 UiMessageBox_GetDef(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x11c);
}

#pragma thumb reset

