// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_02064270 {
    s32 h;
    UnkNode_02064270 *left;
    UnkNode_02064270 *right;
};

extern "C" s32 UiObjectRegistry_GetNodeBalance(void *t, UnkNode_02064270 *n) {
    UnkNode_02064270 *l = n->left;
    s32 hl = 0;
    s32 hr = 0;
    UnkNode_02064270 *r = n->right;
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
