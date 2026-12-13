#include <nitro/types.h>

#pragma thumb on

typedef void (*Fn_020e36c8)(void *a, void *b, void *c);
extern Fn_020e36c8 data_0212ce28;
void func_020e36e0(void);

void func_020e36c8(void *a, void *b, void *c) {
    if (data_0212ce28) {
        data_0212ce28(a, b, c);
    } else {
        func_020e36e0();
    }
}

#pragma thumb reset
