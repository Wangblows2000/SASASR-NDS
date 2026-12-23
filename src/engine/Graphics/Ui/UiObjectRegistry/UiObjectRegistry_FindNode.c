// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_02064138 {
    u32 f0;
    UnkNode_02064138 *left;
    UnkNode_02064138 *right;
    u32 fc;
    u32 key;
};

struct UnkTree_02064138 {
    UnkNode_02064138 *root;
};

extern "C" UnkNode_02064138 *UiObjectRegistry_FindNode(UnkTree_02064138 *t, const u32 *key) {
    UnkNode_02064138 *n = t->root;
    while (n != 0) {
        BOOL eq;
        u32 a = n->key;
        u32 b = *key;
        eq = FALSE;
        if (!(a < b) && !(b < a)) {
            eq = TRUE;
        }
        if (eq) {
            break;
        }
        if (a < b) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}

#pragma thumb reset
