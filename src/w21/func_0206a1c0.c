#include <nitro/types.h>
#include "w15/var.h"
void func_0206a158(UnkVar_w15 *out, void *vm);
u32 func_020e378c(const char *s);
s32 func_02060de8(const char *s, u32 len, u32 poly);
void func_0206c524(void *vm, s32 v);
#pragma thumb on
void func_0206a1c0(void *vm) {
    UnkVar_w15 t;
    const char *s;
    func_0206a158(&t, vm);
    s = (const char *)t.a;
    func_0206c524(vm, func_02060de8(s, func_020e378c(s), 0x04c11db7));
    func_0206c784(&t);
}
#pragma thumb reset
