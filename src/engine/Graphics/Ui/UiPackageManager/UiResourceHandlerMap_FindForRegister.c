// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_02065a40 {
    UnkNode_02065a40 *left;
    UnkNode_02065a40 *right;
    UnkNode_02065a40 *parent;
    u32 key;
};

struct UnkMap_02065a40 {
    u32 f0;
    UnkNode_02065a40 header;
};

struct UnkIter_02065a40 {
    UnkNode_02065a40 *node;
};

extern "C" void UiResourceHandlerMap_FindForRegister(UnkIter_02065a40 *out, UnkMap_02065a40 *m, const u32 *key) {
    UnkNode_02065a40 *y = &m->header;
    UnkNode_02065a40 *x = m->header.left;
    while (x != 0) {
        if (!(x->key < *key)) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    if (y == &m->header || *key < y->key) {
        y = &m->header;
    }
    out->node = y;
}

#pragma thumb reset
