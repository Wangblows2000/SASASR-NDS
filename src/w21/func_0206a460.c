#include <nitro/types.h>
#include "w15/var.h"
void func_0206a158(UnkVar_w15 *out, void *vm);
u32 func_020e378c(const char *s);
void func_020e1294(void *d, const void *s, u32 n);
void *func_0206c9d4(const char *s, u32 n);
void func_0206c56c(void *vm, void *str);
#pragma thumb on
void func_0206a460(void *vm) {
    char buf[0x100];
    UnkVar_w15 a;
    UnkVar_w15 b;
    const char *sb;
    u32 lb, la;
    func_0206a158(&a, vm);
    func_0206a158(&b, vm);
    sb = (const char *)b.a;
    lb = func_020e378c(sb);
    la = func_020e378c((const char *)a.a);
    func_020e1294(buf, sb, lb);
    func_020e1294(buf + lb, (const char *)a.a, la + 1);
    func_0206c56c(vm, func_0206c9d4(buf, lb + la + 1));
    func_0206c784(&b);
    func_0206c784(&a);
}
#pragma thumb reset
