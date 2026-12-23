// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

struct UnkTree_02064878 {
    W20Scene *root;
};

extern "C" void *_Znwm(u32);
extern "C" W20Scene *UiScene_ctor(W20Scene *, void *);
extern "C" void UiSceneManager_Rebalance(UnkTree_02064878 *);

extern "C" void UiSceneManager_AddScenes(UnkTree_02064878 *t, u32 *data) {
    u32 count = *data++;
    u32 i;
    for (i = 0; i < count; i++) {
        W20Scene *o = (W20Scene *)_Znwm(0x34);
        W20Scene *n;
        if (o != 0) {
            o = UiScene_ctor(o, data);
        }
        o->left = 0;
        o->right = 0;
        o->parent = 0;
        o->h = 0;
        n = t->root;
        if (n == 0) {
            t->root = o;
        } else {
            while (n != 0) {
                BOOL eq = FALSE;
                if (!(n->f20 < o->f20) && !(o->f20 < n->f20)) {
                    eq = TRUE;
                }
                if (eq) {
                    goto next;
                }
                if (n->f20 < o->f20) {
                    if (n->right != 0) {
                        n = n->right;
                    } else {
                        n->right = o;
                        o->parent = n;
                        break;
                    }
                } else {
                    if (n->left != 0) {
                        n = n->left;
                    } else {
                        n->left = o;
                        o->parent = n;
                        break;
                    }
                }
            }
            UiSceneManager_Rebalance(t);
        }
    next:
        data += 6;
    }
}

#pragma thumb reset
