#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

s32 func_0206f280(void);
s32 func_0206f9ac(void);
s32 func_0206f9e0(void);
s32 func_0206f9e8(void *p);
s32 func_0206fa00(void *p);

s32 func_0206f960(void) {
    void *p = func_0206f1cc(1);
    s32 k = func_0206f280();
    if (k < 4) {
        return func_0206f9ac();
    }
    if (k < 5) {
        return func_0206f9e0();
    }
    if (k == 5) {
        return func_0206f9e8(p);
    }
    if (k == 7) {
        return -0xc5a7;
    }
    if (k == 8) {
        return -0xc60b;
    }
    return func_0206fa00(p);
}

#pragma thumb reset
