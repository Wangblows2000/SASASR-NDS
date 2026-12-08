#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020d3120(u32 v);
BOOL func_020d46f4(void);
void func_020d4810(void (*cb)(void *));
s32 func_020d41ac(void);
void func_020d41d8(void *arg);

s32 func_020d41e0(void) {
    s32 ret = 1;
    s32 e = func_020d83fc();
    if (data_021295f0.work[0x50d] == 0) {
        func_020d3120(0);
    } else if (*(u16 *)(data_021295f0.work + 0x526) == 0) {
        *(u32 *)(data_021295f0.work + 0x5e4) = 0;
        *(u16 *)(data_021295f0.work + 0x526) = 1;
        if (func_020d46f4()) {
            func_020d4810(func_020d41d8);
            ret = 0;
        } else {
            ret = func_020d41ac();
        }
    }
    func_020d8410(e);
    return ret;
}

#pragma thumb reset
