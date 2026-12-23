// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct UnkStruct_02063390_Node {
    u32 f0;
    struct UnkStruct_02063390_Node *left;
    struct UnkStruct_02063390_Node *right;
    u32 fc;
    u32 key;
} UnkStruct_02063390_Node;

typedef struct {
    u8 pad0[0xc];
    UnkStruct_02063390_Node nil;
    u8 pad20[0x18];
    UnkStruct_02063390_Node *root;
} UnkStruct_02063390;

#pragma always_inline on
static inline BOOL KeyEq(u32 a, u32 b) {
    BOOL r = FALSE;
    if (!(a < b) && !(b < a)) {
        r = TRUE;
    }
    return r;
}

#pragma thumb on
UnkStruct_02063390_Node *UiSceneManager_FindDrawLayer(UnkStruct_02063390 *t, u32 key) {
    UnkStruct_02063390_Node *n;
    if (key == 0) {
        return &t->nil;
    }
    n = t->root;
    while (n != NULL) {
        if (KeyEq(n->key, key)) {
            break;
        }
        if (n->key < key) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}
#pragma thumb reset
