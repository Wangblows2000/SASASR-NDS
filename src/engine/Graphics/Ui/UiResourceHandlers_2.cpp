// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiResourceHandlers.h"

extern "C" void _ZdlPv(void *p);

#pragma thumb on

void UiResourceHandlerMap_RotateLeft(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (*(u32 *)p1 == (s32)p0) {
        *(u32 *)p1 = t0;
    }
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)t0;
    s32 t1 = *(u32 *)t0;
    if (t1 != 0) {
        UiResourceHandlerMap_SetNodeParent((u8 *)(t1 + 0x8), (s32)p0);
    }
    UiResourceHandlerMap_CopyNodeParent((u32 *)(t0 + 0x8), (const u32 *)((u8 *)p0 + 0x8));
    s32 t2 = (*(u32 *)((u8 *)p0 + 0x8) & ~1);
    if ((s32)p0 == *(u32 *)(*(u32 *)((u8 *)p0 + 0x8) & ~1)) {
        *(u32 *)t2 = t0;
    } else {
        *(u32 *)((u8 *)t2 + 0x4) = t0;
    }
    *(u32 *)t0 = (u32)p0;
    UiResourceHandlerMap_SetNodeParent(((u8 *)p0 + 0x8), t0);
}

void UiResourceHandlerMap_RotateRight(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p0;
    if (*(u32 *)p1 == (s32)p0) {
        *(u32 *)p1 = t0;
    }
    *(u32 *)p0 = *(u32 *)((u8 *)t0 + 0x4);
    s32 t1 = *(u32 *)((u8 *)t0 + 0x4);
    if (t1 != 0) {
        UiResourceHandlerMap_SetNodeParent((u8 *)(t1 + 0x8), (s32)p0);
    }
    UiResourceHandlerMap_CopyNodeParent((u32 *)(t0 + 0x8), (const u32 *)((u8 *)p0 + 0x8));
    s32 t2 = (*(u32 *)((u8 *)p0 + 0x8) & ~1);
    if ((s32)p0 == *(u32 *)(*(u32 *)((u8 *)p0 + 0x8) & ~1)) {
        *(u32 *)t2 = t0;
    } else {
        *(u32 *)((u8 *)t2 + 0x4) = t0;
    }
    *(u32 *)((u8 *)t0 + 0x4) = (u32)p0;
    UiResourceHandlerMap_SetNodeParent(((u8 *)p0 + 0x8), t0);
}

#pragma thumb reset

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

extern "C" void UiResourceHandlerMap_SetNodeColor(UiResourceHandlerMap *p, BOOL on) {
    if (on) {
        (*(u32 *)&p->leftmost) |= 1;
    } else {
        (*(u32 *)&p->leftmost) &= ~1;
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" void UiResourceHandlerMap_CopyNodeParent(u32 *a, const u32 *b) {
    *a = (*b & ~1) | (*a & 1);
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiResourceHandlerMap_SetNodeParent(u8 *p0, s32 p1) {
    *(u32 *)p0 = ((s32)p1 | (1 & *(u32 *)p0));
}

void UiResourceHandlerMap_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = (u32)((u8 *)p0 + 0x4);
}

s32 UiResourceHandlerMap_dtor(s32 p0) {
    ((s32 (*)(...))UiResourceHandlerMap_dtorTree)();
    return (s32)p0;
}

s32 UiResourceHandlerMap_dtorTree(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        UiResourceHandlerMap_DestroyNodes(p0, (UnkNode_0206534c *)t0);
    }
    return (s32)p0;
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" void UiResourceHandlerMap_DestroyNodes(void *t, UnkNode_0206534c *n) {
    if (n->left != 0) {
        UiResourceHandlerMap_DestroyNodes(t, n->left);
    }
    if (n->right != 0) {
        UiResourceHandlerMap_DestroyNodes(t, n->right);
    }
    _ZdlPv(n);
}

#pragma thumb reset
#pragma optimize_for_size reset

