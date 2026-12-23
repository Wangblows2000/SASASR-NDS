#ifndef W20_MAP_H
#define W20_MAP_H
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */
#include <nitro/types.h>
#include <w20/obj.h>

#ifdef __cplusplus
struct W20MapNode {
    u32 f0;
    W20MapNode *left;
    W20MapNode *right;
    u32 fc;
    u32 key;
};

struct W20Map {
    W20MapNode *root;
};

extern "C" W20MapNode *UiObjectRegistry_FindNode(W20Map *t, const u32 *key);

/* static_cast from the embedded node base (at +4) to the owner */
struct W20MapBase0 {
    u32 f0;
};
struct W20MapOwner : W20MapBase0, W20MapNode {
};

static inline void *W20Map_Owner(W20MapNode *n) {
    return static_cast<W20MapOwner *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20VBase {
    W20_VTABLE
};
struct W20MapVOwner : W20VBase, W20MapNode {
};

static inline W20MapVOwner *W20Map_Find(W20Map *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner *>(UiObjectRegistry_FindNode(m, &k));
}
#endif

#endif
