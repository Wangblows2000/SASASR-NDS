#include <nitro/types.h>

extern void *data_02121bdc;
s32 func_020b84ac(void);
void func_020b8174(void *s);
BOOL func_020b8154(void *s);
void func_020b8400(void);
s32 func_020b91c0(void);
void func_020b5c04(s32 a);

#pragma thumb on

s32 func_020b851c(void) {
    s32 r;

    if (data_02121bdc != NULL) {
        r = func_020b84ac();
        if (r == 0) {
            func_020b8174(data_02121bdc);
            if (func_020b8154(data_02121bdc)) {
                data_02121bdc = NULL;
            }
            r = -26;
        }
        func_020b8400();
    } else if (func_020b91c0()) {
        r = 0;
        func_020b5c04(0);
    } else {
        r = -26;
    }
    return r;
}

#pragma thumb reset
