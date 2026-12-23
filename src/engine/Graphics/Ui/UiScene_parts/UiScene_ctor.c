// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#define W20_V8(a) virtual s32 v##a##0(...); virtual s32 v##a##1(...); virtual s32 v##a##2(...); virtual s32 v##a##3(...); \
    virtual s32 v##a##4(...); virtual s32 v##a##5(...); virtual s32 v##a##6(...); virtual s32 v##a##7(...);
#define W20_VTABLE \
    W20_V8(0) W20_V8(1) W20_V8(2) W20_V8(3) W20_V8(4) W20_V8(5) W20_V8(6) W20_V8(7)

struct W20Node {
    u32 f0;
    W20Node *next;
    W20Node *prev;
};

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
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneRes {
    u32 f0;
    u32 count;
    u32 f8;
    u32 *keys;
};

struct W20SceneEntry {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene *left;
    W20Scene *right;
    W20Scene *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern u32 gUiCurrentPackage;
extern "C" void UiSceneMapNode_ctor(W20Scene *);
extern "C" void *_Znam(u32);

extern "C" W20Scene *UiScene_ctor(W20Scene *p, W20SceneRes *res) {
    u32 *keys;
    u32 i;
    UiSceneMapNode_ctor(p);
    p->f2c = 0;
    p->f2d = 0;
    p->f20 = 0;
    p->f24 = 0;
    p->f28 = 0;
    p->f30 = 0;
    p->f10 = 0;
    p->f18 = 0;
    p->f30 = gUiCurrentPackage;
    p->f1c = res;
    p->f20 = res->f0;
    p->f24 = &res->count;
    if (res->count != 0) {
        p->f28 = (W20SceneEntry *)_Znam(res->count * 8);
    }
    keys = p->f1c->keys;
    for (i = 0; i < *p->f24; i++) {
        p->f28[i].key = &keys[i];
        p->f28[i].obj = 0;
    }
    return p;
}

#pragma thumb reset
