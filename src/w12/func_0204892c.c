#include <nitro/types.h>

#pragma thumb on

void func_020ddaec(u32);
void func_020ddb4c(u32, u32);
void func_020dda1c(u32, u32);
void func_020dda20(u32, u32);
void func_020dda24(u32, u32);
void func_020dda38(u32, u32);

void func_0204892c(u32 a, u32 code, u32 b) {
    switch (code) {
    case 0:
        func_020ddaec(a);
        return;
    case 1:
        func_020ddb4c(a, b);
        return;
    case 2:
        func_020dda1c(a, b);
        return;
    case 3:
        func_020dda20(a, b);
        return;
    case 4:
        func_020dda24(a, b);
        return;
    case 5:
        func_020dda38(a, b);
        return;
    }
}

#pragma thumb reset
