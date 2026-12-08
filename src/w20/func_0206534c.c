// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_0206534c {
    UnkNode_0206534c *left;
    UnkNode_0206534c *right;
};

extern "C" void func_02038344(void *);

extern "C" void func_0206534c(void *t, UnkNode_0206534c *n) {
    if (n->left != 0) {
        func_0206534c(t, n->left);
    }
    if (n->right != 0) {
        func_0206534c(t, n->right);
    }
    func_02038344(n);
}

#pragma thumb reset
