// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

void func_02076a2c(s32 state);
s32 func_02077364(void *a, void *b, void *c);
s32 func_020774a8(void *a, void *b, void *c);
s32 func_02077584(void *a, void *b, void *c);

s32 func_02077310(s32 mode, void *a, void *b, void *c) {
    switch (mode) {
    case 0:
        func_02076a2c(2);
        return func_02077364(a, b, c);
    case 1:
        func_02076a2c(3);
        return func_020774a8(a, b, c);
    case 2:
        func_02076a2c(5);
        return func_02077584(a, b, c);
    }
    return -1;
}

#pragma thumb reset
