// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_0206503c {
    s32 h;
    UnkNode_0206503c *left;
    UnkNode_0206503c *right;
};

extern "C" s32 UiSceneManager_GetNodeBalance(void *t, UnkNode_0206503c *n) {
    UnkNode_0206503c *l = n->left;
    s32 hl = 0;
    s32 hr = 0;
    UnkNode_0206503c *r = n->right;
    if (l != 0) {
        hl = l->h + 1;
    }
    if (r != 0) {
        hr = r->h + 1;
    }
    if (hl > hr) {
        n->h = hl;
    } else {
        n->h = hr;
    }
    return hl - hr;
}

#pragma thumb reset
