// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiResourceHandlers.h"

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

extern "C" void UiResourceHandler_Relocate(void *p, u8 *base, UnkFix_02065120 *e) {
    while (e->type != 0) {
        u32 off = e->off;
        e++;
        *(u8 **)(base + off) = base + *(u32 *)(base + off);
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" void UiResourceHandlerMap_FindNode(UiResourceHandlerMap *out, UnkMap_02065134 *m, const u32 *key) {
    UnkNode_02065134 *y = &m->header;
    UnkNode_02065134 *x = m->header.left;
    while (x != 0) {
        if (!(x->key < *key)) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    if (y == &m->header || *key < y->key) {
        out->count = (u32)&m->header;
    } else {
        out->count = (u32)y;
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" void UiResourceHandlerMap_Find(UnkIter_02065168 *out, void *m, const u32 *key) {
    UnkIter_02065168 t;
    ((void (*)(UnkIter_02065168 *, void *, const u32 *))UiResourceHandlerMap_FindNode)(&t, m, key);
    *out = t;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiResourceHandlerMap_End(u8 *p0, s32 p1) {
    *(u32 *)p0 = (u32)((u8 *)p1 + 0x4);
}

#pragma thumb reset

