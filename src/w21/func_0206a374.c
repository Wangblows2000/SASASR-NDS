#include <nitro/types.h>
#include "w15/var.h"
void func_0206a158(UnkVar_w15 *out, void *vm);
s32 func_020e3870(const char *a, const char *b);
void func_0206c500(void *vm, BOOL v);
#pragma thumb on
void func_0206a374(void *vm) {
    UnkVar_w15 a;
    UnkVar_w15 b;
    func_0206a158(&a, vm);
    func_0206a158(&b, vm);
    func_0206c500(vm, func_020e3870((const char *)b.a, (const char *)a.a) != 0);
    func_0206c784(&b);
    func_0206c784(&a);
}
#pragma thumb reset
