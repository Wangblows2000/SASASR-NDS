// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

struct UnkTree_02064f04 {
    W20Scene *root;
};

extern "C" W20Scene *UiSceneManager_FindScene(UnkTree_02064f04 *t, const u32 *key) {
    W20Scene *n = t->root;
    while (n != 0) {
        BOOL eq;
        u32 a = n->f20;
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
