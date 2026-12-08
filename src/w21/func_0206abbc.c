#include <nitro/types.h>
#include "w15/var.h"
s32 func_0206a150(void *vm);
void func_0206a158(UnkVar_w15 *out, void *vm);
u32 func_020e378c(const char *s);
u32 func_0206a688(char *out, s32 v);
void func_020e1294(void *d, const void *s, u32 n);
void *func_0206c9d4(const char *s, u32 n);
void func_0206c56c(void *vm, void *str);
#pragma thumb on
void func_0206abbc(void *vm) {
    char buf[0x100];
    char tmp[0x40];
    UnkVar_w15 a;
    u32 la, n;
    s32 x = func_0206a150(vm);
    func_0206a158(&a, vm);
    la = func_020e378c((const char *)a.a);
    n = func_0206a688(tmp, x);
    func_020e1294(buf, (const char *)a.a, la);
    func_020e1294(buf + la, tmp, n + 1);
    func_0206c56c(vm, func_0206c9d4(buf, la + n + 1));
    func_0206c784(&a);
}
#pragma thumb reset
