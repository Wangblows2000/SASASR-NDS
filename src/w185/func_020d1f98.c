#include <nitro/types.h>
void func_020d13fc(void *a, u32 b, void *c);
#pragma thumb on
void func_020d1f98(void *a, u16 v) {
    u16 t = v;
    func_020d13fc(a, 0xd, &t);
}
#pragma thumb reset
