#include <nitro/types.h>
#include <w40/soc.h>

s32 func_020b722c(void *cfg);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d5174(void *dst, s32 v, u32 n);
void func_020b72a0(void *s, void *cfg);
void func_020b88f8(void *s);

#pragma thumb on

void *func_020b71e8(void *cfg) {
    s32 size = func_020b722c(cfg);
    u32 e = func_020d83fc();
    void *s = data_021136cc->alloc(size);

    if (s != NULL) {
        func_020d5174(s, 0, size);
        func_020b72a0(s, cfg);
        func_020b88f8(s);
    }
    func_020d8410(e);
    return s;
}

#pragma thumb reset
