// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiScissor.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"

extern "C" void _ZdlPv(void *p);

#pragma optimize_for_size on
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

#pragma thumb on

struct UnkStruct_0206508c {
    W20_VTABLE
    u8 pad4[0xcc];
    UnkDef_0206508c *fd0;
    void *fd4;
    u8 padd8[0x11c - 0xd8];
    UiScissorDef *f11c;
};

extern "C" UnkStruct_0206508c *UiScissor_ctor(UnkStruct_0206508c *p, UnkDef_0206508c *def) {
    UiObject_ctor((u8 *)p);
    *(u8 **)p = UiScissor_vtable;
    p->fd0 = def;
    p->f11c = def->f8;
    p->f11c->track = (UiKeyframeTrack *)UiKeyframeBank_FindTrack((UiKeyframeBank *)(def->fc + 0x2ac), p->f11c->trackKey);
    p->fd4 = p->f11c->track;
    UiObject_InitState((UnkStruct_020632c8 *)p, def);
    p->v34();
    p->v17();
    return p;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiScissor_dtor(s32 p0) {
    ((s32 (*)(...))UiObject_dtorBase)();
    return (s32)p0;
}

s32 UiScissor_deletingDtor(s32 p0) {
    ((s32 (*)(...))UiObject_dtorBase)();
    _ZdlPv((void *)p0);
    return (s32)p0;
}

s32 UiScissor_GetSize(void) {
    return 0x120;
}

void UiScissor_UpdateTransform(void) {
}

s32 UiScissor_GetLayer(void) {
    return 0;
}

s32 UiScissor_GetDef(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x11c);
}

s32 UiScissor_Draw(void) {
    return 0;
}

#pragma thumb reset

