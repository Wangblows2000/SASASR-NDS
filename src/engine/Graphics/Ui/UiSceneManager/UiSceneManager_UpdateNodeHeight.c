// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_02065064 {
    s32 h;
    UnkNode_02065064 *left;
    UnkNode_02065064 *right;
};

extern "C" void UiSceneManager_UpdateNodeHeight(void *t, UnkNode_02065064 *n) {
    UnkNode_02065064 *l = n->left;
    s32 hl = 0;
    s32 hr = 0;
    UnkNode_02065064 *r = n->right;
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
}

#pragma thumb reset
