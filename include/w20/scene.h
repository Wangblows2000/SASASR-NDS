#ifndef W20_SCENE_H
#define W20_SCENE_H
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */
#include <nitro/types.h>
#include <w20/obj.h>

#ifdef __cplusplus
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

struct W20Registry {
    u32 f0;
    void *f4;
};
extern W20Registry gUiObjects;

extern "C" W20Obj *UiObjectRegistry_Find(W20Registry *, u32);
#endif

#endif
