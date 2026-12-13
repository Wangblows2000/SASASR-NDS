#include <nitro/types.h>

typedef void (*CtorFunc)(void);
extern CtorFunc ARM9_CTOR_START[];

#pragma thumb on

void func_020ea2a0(void) {
    CtorFunc *p;
    for (p = ARM9_CTOR_START; p != NULL && *p != NULL; p++) {
        (*p)();
    }
}

#pragma thumb reset
