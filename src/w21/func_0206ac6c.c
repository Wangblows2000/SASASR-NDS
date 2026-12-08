#include <nitro/types.h>
#include "w15/var.h"
BOOL func_0206a140(void *vm);
void func_0206a158(UnkVar_w15 *out, void *vm);
u32 func_020e378c(const char *s);
u32 func_0206a678(char *out, BOOL v);
void func_020e1294(void *d, const void *s, u32 n);
void *func_0206c9d4(const char *s, u32 n);
void func_0206c56c(void *vm, void *str);
#pragma thumb on
void func_0206ac6c(void *vm) {
    char buf[0x100];
    char tmp[0x40];
    UnkVar_w15 a;
    u32 la, n;
    func_0206a158(&a, vm);
    n = func_0206a678(tmp, func_0206a140(vm));
    la = func_020e378c((const char *)a.a);
    func_020e1294(buf, tmp, n);
    func_020e1294(buf + n, (const char *)a.a, la + 1);
    func_0206c56c(vm, func_0206c9d4(buf, n + la + 1));
    func_0206c784(&a);
}
#pragma thumb reset
