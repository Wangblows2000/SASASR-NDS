// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_02065134 {
    UnkNode_02065134 *left;
    UnkNode_02065134 *right;
    UnkNode_02065134 *parent;
    u32 key;
};

struct UnkMap_02065134 {
    u32 f0;
    UnkNode_02065134 header;
};

struct UnkIter_02065134 {
    UnkNode_02065134 *node;
};

extern "C" void UiResourceHandlerMap_FindNode(UnkIter_02065134 *out, UnkMap_02065134 *m, const u32 *key) {
    UnkNode_02065134 *y = &m->header;
    UnkNode_02065134 *x = m->header.left;
    while (x != 0) {
        if (!(x->key < *key)) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    if (y == &m->header || *key < y->key) {
        out->node = &m->header;
    } else {
        out->node = y;
    }
}

#pragma thumb reset
